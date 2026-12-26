# DRC2027 実機統合計画

## 接続と実装範囲

```text
PC / ROS 2 Jazzy
  D435i ─ USB ─ realsense2_camera ─ RGB・Depth・点群・IMU・CameraInfo・TF
  G2 ─ 専用シリアル ─ ydlidar_ros2_driver ─ /scan ─ scan_monitor
  車体・機構指令 ─ stm32_bridge_node ⇄ UART v1 ⇄ STM32H563ZI
                                                ├ 安全状態・速度PI・メカナム順逆運動学
                                                ├ FDCAN ⇄ C620 ×4 ⇄ M3508 P19 ×4
                                                └ 機構インターフェース（出力禁止）
```

画像・点群・LiDAR は PC 内で処理する。自律移動・自己位置推定・タスク管理・障害物回避は後続工程。UART v1 は変更しない。機構の実出力は引き続き無効。

## C620 と STM32

[DJI C620 取扱説明書 pp.14–17,20](https://rm-static.djicdn.com/tem/17348/RoboMaster%20C620%20Brushless%20DC%20Motor%20Speed%20Controller%20V1.01.pdf) に合わせて FDCAN を Classic CAN 1 Mbit/s、標準11 bit、DATA、DLC 8、BRS 無効で使う。UART と異なり CAN の各16 bitは上位 byte から送る。

|内容|形式|
|---|---|
|指令|0x200 は ID 1〜4、0x1FF は ID 5〜8。各2 B、昇順。符号付き ±16384 が ±20 A に対応|
|受信|0x200 + ID。0–1 B ローター角 0〜8191、2–3 B RPM、4–5 B 実トルク電流生値、6 B 温度 ℃、7 B 未使用|
|車輪対応|id と polarity を FL, FR, RL, RR 順に指定。重複、未指定、グループ混在を拒否。指令が4台一括なので専用バスで1グループを占有する|
|MOTION|各輪の累積モーター角 mrad、RPM、電流 mA と車体速度。温度は STM32 内の監視用。UART の予約ビットは使用しない|
|STATUS|車輪異常は error_flags b10。異常状態では再 ARM 禁止。通信復旧だけでは再始動しない|

速度・電流の負方向は signed 16 bit 二の補数として解釈する。実機で正逆両方向を照合する。指令の A 換算と受信の A 換算は別設定。取扱説明書の実電流欄に換算係数の記載がないため、feedback_ma_per_count は既定0。未確認時は生値のみ保持し MOTION の電流 bit を落とす。この場合 MotorFeedback.valid は既存仕様により false。個別有効性は ChassisFeedback.valid_mask を参照する。正の係数が確認されるまで送信許可は成立しない。テストの係数を実機に流用しない。

### CubeMX 結合手順

1. 専用 CAN トランシーバ、終端、配線、電源、独立した非常停止経路を確認する。FDCAN インスタンス、クロック、GPIO、割り込みは機体担当が決定する。HAL_FDCAN_MODULE_ENABLED を有効化し、stm32h5xx_hal_fdcan.c、App/c620.cpp、Hal/c620_hal.cpp を追加。DRC_FDCAN を C/C++ 両方で定義する。
2. 初期化済み・未開始の HAL ハンドルと分周後の実クロックを CanBoard に指定。nominal prescaler × (1 + Seg1 + Seg2) × 1,000,000 と照合する。SJW、サンプル点、クロック精度は基板で確認。HAL_FDCAN_RxFifo0Callback を drc_can_rx、ErrorCallback と ErrorStatusCallback を drc_can_fault へ転送。IRQ から HAL_FDCAN_IRQHandler を呼ぶ。
3. CubeMX初期化後、drc_start より前に C++ から drc::bind_c620 を一度だけ呼ぶ。失敗なら起動禁止。標準の standalone.c は未結線で呼ばない。enable_tx=false ではバスモニターのみ。受信のみのノードは ACK を送らないため試験バスの構成にも注意する。
4. 独立タイマーの drc_safety_1ms が CAN 受信キュー、途絶、異常、指令期限を検査する。既定フィードバックは1 kHz/台。4台＋指令1 kHzで毎秒5000フレーム、1 Mbit/sに対し1フレーム135 bitと仮定すると約67.5%。再送・他ノード・ISR遅延は別途実測が必要。エンコーダは初回をゼロとして最短差を累積。欠測や半回転の曖昧さを検出したら異常扱い。
5. 駆動試験前に実測した半径・半長・半幅・モーター軸/車輪軸比、ローラー配置、回転上限、温度・電流・受信期限・速度制限、PI ゲイン、実電流換算を承認する。C620Config の kp は mA/rpm、ki は mA/(rpm·s)。機体側 permit と inhibit は割り込み内で実行できる独立した入出力に結ぶ。実機用の永続起動世代と安全回路も必要。機構出力との同時有効化は禁止。
6. 全輪の新鮮な計測、機体側許可、UART ARM・中立・ACTIVE が成立して初めて車体速度から各輪の電流を生成する。非常停止、危険状態ではゼロ電流を要求する。Bus-Off、受信 FIFO 取りこぼし、前回送信未完了、過温、途絶等では異常を保持し inhibit を要求する。CAN 断線中のゼロ指令到達と物理停止は保証できない。実装した CAN 障害ラッチの復帰には基板側の安全確認と再初期化が必要。

## PC 側センサー

[RealSense ROS](https://github.com/realsenseai/realsense-ros) の rs_launch.py に D435i の選択、color/depth、align_depth、pointcloud、accel、gyro、publish_tf を指定。IMU は合成せず別ストリーム。USB の帯域・実際の配信レートは実測する。

|データ|既定の購読候補|
|---|---|
|RGB と校正|/camera/camera/color/image_raw、/camera/camera/color/camera_info|
|Depth と校正|/camera/camera/depth/image_rect_raw、/camera/camera/depth/camera_info|
|カラー整列深度|/camera/camera/aligned_depth_to_color/image_raw|
|点群|/camera/camera/depth/color/points (sensor_msgs/PointCloud2)|
|加速度・角速度|/camera/camera/accel/sample、/camera/camera/gyro/sample|
|内部 TF|/tf_static、動的配信設定時 /tf|
|距離・周期|/scan の ranges [m]、scan_time [s]、time_increment [s]|
|スキャン監視|/diagnostics の drc/g2_scan に有効点数、最近接距離、周期、到着間隔。500 ms 未着で STALE|
|最近接点|/drc/nearest_return (geometry_msgs/PointStamped)。元の時刻・座標系を維持。有効点なしでは配信しない|

G2 は [公式SDKの機種表](https://github.com/YDLIDAR/YDLidar-SDK/blob/bb4296c870efbcc63b9a3c0fb683c258a9e1a1b3/doc/Dataset.md) に従いモデル15を対象とする。公式 [ROS 2 ドライバの G2.yaml](https://github.com/YDLIDAR/ydlidar_ros2_driver/blob/632e8094b7707443d3930d9e6ab9a94b9396b4c6/params/G2.yaml) と SDK で複数の値が異なる。今回は SDK の 5 ksample/s、8 bit 強度、0.28〜16 m を採用し要求周波数は10 Hz。実機型番、軸と反転設定を既知の障害物で検証する。G2A、G2C には流用しない。

スキャン監視はデータ受信品質を示す。ハードウェア自己診断や安全停止の代替には使わない。最近接点は全周の単一反射で、障害物判定や進路の安全判定は含まない。base_link と laser_frame・camera_link 間の外部 TF は実測後に追加する。未校正のゼロ変換は配信しない。

## 受入順序

1. 出力隔離のまま UART 実機疎通、世代管理、単一輪ずつの CAN ID・極性・温度・電流較正を確認。
2. D435i と G2 で上表の型、配信レート、時刻、TF、切断復帰を確認。USB 負荷時に UART の指令期限も測定。
3. 独立停止回路を確認してから、浮かせた車輪で電流制限・速度制御・通信断・停止距離試験を実施。荷重試験と機構制御は別承認。
4. 校正済みのセンサーと車体速度を自己位置推定、障害物検出、自律移動、タスク管理へ接続する。
