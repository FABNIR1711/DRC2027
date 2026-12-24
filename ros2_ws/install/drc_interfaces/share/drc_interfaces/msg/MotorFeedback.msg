std_msgs/Header header

# 各モーターの回転速度 [rpm]
float32[4] motor_rpm

# 各モーターの累積回転角 [rad]
float32[4] motor_position

# モーター電流 [A]
float32[4] motor_current

# エンコーダ・モーター情報が有効か
bool valid
