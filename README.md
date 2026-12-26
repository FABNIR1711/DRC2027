# DRC2027

ROS 2 Jazzy 搭載の PC が車体速度と機構動作を指示し、STM32H563ZI がメカナム運動学、モーター制御、指令の期限監視を担当する移動ロボットの制御ソフトウェアです。

**実機出力は既定で無効です。** 最初に下のホスト試験を実行してください。非常停止には独立したハードウェア経路が必要です。通信による STOP では非常停止を解除できません。

|場所|内容|
|---|---|
|[ros2_ws/src/drc_hardware](ros2_ws/src/drc_hardware)|UART ブリッジ、センサー起動、スキャン監視|
|[ros2_ws/src/drc_interfaces](ros2_ws/src/drc_interfaces)|ROS 2 メッセージ定義|
|[common](common)|PC と MCU が共用する UART v1 通信処理とテスト|
|[stm32/DRC2027](stm32/DRC2027)|制御コア、HAL 接続、モックとテスト|
|[UART 仕様書](docs/interfaces/uart_protocol_v1.md)|パケット定義、状態遷移、検査用バイト列|
|[実機統合計画](docs/interfaces/hardware_integration.md)|C620・M3508 P19、D435i、G2 の接続条件と検証順序|

UART は 230400 bps、8N1。旧 USB CDC 案との配線整合は未確認です。IM920、TSD10、吸引ポンプの実機連携も未検証です。ROS パッケージだけを取り出すと共通ヘッダーと仕様書が不足するため、リポジトリ全体を使います。

## ビルドと検証

### PC とホスト試験

Ubuntu 24.04、ROS 2 Jazzy、colcon、CMake、C++17、Python 3、rclpy、std_srvs、launch_ros が必要。
リポジトリルートから実行する。既存の生成物を使わず、別の作業領域を作成する。

```bash
source /opt/ros/jazzy/setup.bash
export OUT="$(mktemp -d)"
colcon --log-base "$OUT/log" build --base-paths ros2_ws/src \
  --build-base "$OUT/build" --install-base "$OUT/install" --cmake-args -DBUILD_TESTING=ON
colcon --log-base "$OUT/log" test --base-paths ros2_ws/src \
  --build-base "$OUT/build" --install-base "$OUT/install" --return-code-on-test-failure
ctest --test-dir "$OUT/build/drc_hardware" --output-on-failure
cmake -S stm32/DRC2027 -B "$OUT/host"
cmake --build "$OUT/host" -j4
ctest --test-dir "$OUT/host" --output-on-failure
source "$OUT/install/local_setup.bash"
```

### 疑似端末によるROS 2統合試験

実機ノードのない専用の ROS domain でのみ実行。モックはホスト試験用の仮想機体で、C620 指令と仮想 RPM 応答を介して車体速度を返す。実センサーは不要。DDSのlocalhost通信が必要。

```bash
ROS_DOMAIN_ID=179 ROS_AUTOMATIC_DISCOVERY_RANGE=LOCALHOST \
  python3 ros2_ws/src/drc_hardware/test/bridge_test.py \
  "$OUT/install/drc_hardware/lib/drc_hardware/stm32_bridge_node" "$OUT/host/mock_stm32"
```

中立入力、明示 ARM、速度とポンプの統合、5つのフィードバック、STOP、再許可、入力途絶、応答消失を検査する。MCU 単体の期限監視試験はこれとは独立に実行する。

### ROS 2 ブリッジ

駆動系を物理的に隔離した通信試験で、事前に検証したデバイスを指定する。起動・再接続時に STOP を送る。serial_test_node との併用は禁止。

```bash
ros2 launch drc_hardware stm32_bridge.launch.py device:="$UART_DEVICE"
```

既定 namespace は /drc。入力は drive_command、mechanism_command、Trigger サービスは request_arm と request_stop。出力は robot_status、link_status、motor_feedback、chassis_feedback、mechanism_status。時刻は同一 PC の実時刻、入力は50 Hz、timeout_ms は80推奨。サービス応答は受付可否のみ。必ず link_status の状態・有効性を確認する。QoS は指令と計測が best effort、状態は reliable。単一の上位調停者を前提とする。

[既定設定](ros2_ws/src/drc_hardware/config/stm32_bridge.yaml) では許可を拒否する。motion_limits は順に mm/s、mm/s、mrad/s の正の上限。safety_profile は承認した設定版の識別子で、文字列の指定だけでは機体側との一致を検証できない。enabled_mechanisms は lift、arm_dc、pump の部分集合で既定は空。空の場合は CONTROL の機構値を中立固定にする。固定通信パラメータの変更と auto_arm は起動時に拒否する。

### STM32H563ZI ビルド

[STM32プロジェクト](stm32/DRC2027) は CubeIDE 用の外部 Makefile 形式。CubeIDE の Existing Projects into Workspace でコピーせず取り込み、必要に応じて C/C++ の Existing Code as Makefile Project を選択する。CubeIDE の GUI での取り込みは未検証。arm-none-eabi-gcc/g++、newlib、C++ヘッダー、Make、CMake を PATH とツールチェーンの探索先に用意する。

SDK はリポジトリ外に置く。検証した版は [ST H5 HAL](https://github.com/STMicroelectronics/stm32h5xx-hal-driver/tree/0970b7c200974f52948b2e8b84f219726a748fef)、[CMSIS Device H5](https://github.com/STMicroelectronics/cmsis-device-h5/tree/884b8dc78e41cbfca008363342b17f4a9e8641f7)、[Arm CMSIS_5](https://github.com/ARM-software/CMSIS_5/tree/55b19837f5703e418ca37894d5745b1dc05e4c91)。各ディレクトリには HAL の Inc と Src、デバイスの Include と Source/Templates/gcc、Core の cmsis_compiler.h が必要。下記の SDK はこれらを置いた親ディレクトリ。

```bash
export DRC_HAL_ROOT="$SDK/stm32h5xx-hal-driver"
export DRC_DEVICE_ROOT="$SDK/cmsis-device-h5"
export DRC_CMSIS_CORE="$SDK/CMSIS_5/CMSIS/Core/Include"
make -C stm32/DRC2027
arm-none-eabi-size stm32/DRC2027/build-arm/drc_inhibited.elf
```

この ELF は ST の STM32H563xx_FLASH.ld と startup_stm32h563xx.s を使用するリンク検証用。TrustZone、メモリ配置、ブート構成は実機と照合していない。実機書き込みは対象外。

### CubeMX 側の結線

ピン・DMA 割り当てが未確定のため .ioc は未作成。以下は UART の結合手順。FDCAN は[実機統合計画](docs/interfaces/hardware_integration.md)を参照。

1. 生成コードは別に保ち、App の .cpp と Hal/drc_hal.cpp、共通ヘッダーの探索先を追加。生成済み main、SysTick、コールバックを使う場合は Hal/standalone.c を除外する。
2. UART、GPIO、クロック、IRQ は基板で決定する。RX は byte 転送で512 B単一ノードの GPDMA 循環リンクリスト、TX は通常転送。RX の半転送・完了・IDLE 通知を有効化する。DMA がバッファへアクセスできるメモリ配置を確認する。
3. 電断耐性を持つ永続記録から一度だけ予約した非ゼロ起動世代を drc_start に渡す。0なら FAULT。固定値を実機で使用しない。永続ストレージは未選定。世代下位32 bit の更新は MCU コアが担当する。
4. RX event、TX complete、UART error を drc_rx_event、drc_tx_done、drc_uart_error に転送する。ベアメタル主ループで drc_poll を頻繁に呼ぶ。独立した1 msタイマーで drc_safety_1ms に非常停止入力を渡す。10 ms以上のポーリング空白、転送異常はラッチし、現 HAL 層は再初期化まで通信を停止する。
5. 走行許可には機体側の独立した承認と安全検証が必要。ボード設定がない場合は計測無効・許可禁止。機構のセンサー入力、永続世代、実機ドライバ、独立監視、機体側の手動確認を配線するまでは隔離試験に限定する。運動学は X 配置のローラーを仮定したモック用モデル。半径、寸法、減速比、符号と配置を実機で確認する。

## C620 ×4・D435i・YDLIDAR G2 の統合

[統合計画・接続条件・Topic 一覧](docs/interfaces/hardware_integration.md) と [統合 launch](ros2_ws/src/drc_hardware/launch/robot.launch.py) を参照。UART v1 を維持。STM32 に C620 用 Classic CAN アダプターと速度 PI を追加した。既定のファームウェアは CAN 未結線・出力無効。

Jazzy の realsense2_camera と診断・センサー用メッセージを利用する。YDLIDAR は対応する SDK とドライバを [セットアップスクリプト](tools/setup/build_g2.sh) で external/ydlidar にビルドする。システムの SDK は変更しない。上の PC ビルドで作った OUT を同じシェルで使用する。

```bash
source /opt/ros/jazzy/setup.bash
tools/setup/build_g2.sh
source external/ydlidar/install/local_setup.bash
source "$OUT/install/local_setup.bash"
ros2 launch drc_hardware robot.launch.py --show-args
```

下記の起動例は一つずつ選択する。G2_PORT と UART_DEVICE は機体で照合した別々のシリアルパスを指定。G2 は起動時に回転を開始する。統合 launch のブリッジは既定で無効。camera_serial は必要に応じて番号のみを指定する。

```bash
# D435i のみ
ros2 launch drc_hardware robot.launch.py lidar:=false
# G2 とスキャン監視のみ
ros2 launch drc_hardware robot.launch.py camera:=false lidar_port:="$G2_PORT"
# センサー2台とブリッジ
ros2 launch drc_hardware robot.launch.py lidar_port:="$G2_PORT" bridge:=true device:="$UART_DEVICE"
```

以下の追加試験は実機ノードのない ROS domain で模擬 LaserScan の正常・無効・途絶を確認する。

```bash
ROS_DOMAIN_ID=176 ROS_AUTOMATIC_DISCOVERY_RANGE=LOCALHOST \
  python3 ros2_ws/src/drc_hardware/test/scan_test.py "$OUT/install/drc_hardware/lib/drc_hardware/scan_monitor"
```
