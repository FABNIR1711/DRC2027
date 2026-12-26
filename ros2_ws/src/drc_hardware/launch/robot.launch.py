"""Start independent PC sensors and optionally the existing UART bridge."""
import os

from ament_index_python.packages import get_package_share_path
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, GroupAction, IncludeLaunchDescription, OpaqueFunction
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def include(name, filename, **args):
    path = get_package_share_path(name) / "launch" / filename
    return GroupAction([IncludeLaunchDescription(
        PythonLaunchDescriptionSource(str(path)), launch_arguments=args.items())])


def setup(context):
    def value(key):
        return LaunchConfiguration(key).perform(context)

    actions = []
    bridge = value("bridge") == "true"
    lidar = value("lidar") == "true"
    device, port = value("device"), value("lidar_port")
    if bridge and not device:
        raise ValueError("device is required for bridge:=true")
    if lidar and not port:
        raise ValueError("lidar_port is required for lidar:=true")
    if bridge and lidar and os.path.realpath(device) == os.path.realpath(port):
        raise ValueError("G2 and STM32 need separate serial devices")
    if bridge:
        actions.append(include("drc_hardware", "stm32_bridge.launch.py",
                               device=device, config=value("bridge_config")))
    if lidar:
        actions.extend([
            Node(package="ydlidar_ros2_driver", executable="ydlidar_ros2_driver_node",
                 name="ydlidar_ros2_driver_node", output="screen", respawn=True, respawn_delay=3.,
                 parameters=[value("lidar_config"),
                             {"port": ParameterValue(port, value_type=str)}]),
            Node(package="drc_hardware", executable="scan_monitor", output="screen")])
    if value("camera") == "true":
        options = {"camera_namespace": "camera", "camera_name": "camera",
                   "device_type": "d435i", "enable_color": "true", "enable_depth": "true",
                   "enable_accel": "true", "enable_gyro": "true", "unite_imu_method": "0",
                   "pointcloud.enable": "true", "align_depth.enable": "true",
                   "publish_tf": "true"}
        if value("camera_serial"):
            options["serial_no"] = "_" + value("camera_serial")
        actions.append(include("realsense2_camera", "rs_launch.py", **options))
    return actions


def generate_launch_description():
    config = get_package_share_path("drc_hardware") / "config"
    toggles = [DeclareLaunchArgument(key, default_value=default, choices=["true", "false"])
               for key, default in (("camera", "true"), ("lidar", "true"), ("bridge", "false"))]
    return LaunchDescription(toggles + [
        DeclareLaunchArgument("camera_serial", default_value=""),
        DeclareLaunchArgument("device", default_value=""),
        DeclareLaunchArgument("lidar_port", default_value=""),
        DeclareLaunchArgument("lidar_config", default_value=str(config / "g2.yaml")),
        DeclareLaunchArgument("bridge_config", default_value=str(config / "stm32_bridge.yaml")),
        OpaqueFunction(function=setup)])
