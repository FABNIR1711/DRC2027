cmake_minimum_required(VERSION 3.8)
project(drc_interfaces)

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/DriveCommand.msg"
  "msg/MotorFeedback.msg"
  "msg/RobotStatus.msg"
  "msg/MechanismCommand.msg"
  "msg/MechanismStatus.msg"
  "msg/ChassisFeedback.msg"
  "msg/LinkStatus.msg"
  DEPENDENCIES std_msgs
)

ament_export_dependencies(rosidl_default_runtime)

ament_package()
