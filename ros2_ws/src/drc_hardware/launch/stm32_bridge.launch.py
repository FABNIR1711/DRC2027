from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_path


def generate_launch_description():
    default = get_package_share_path("drc_hardware") / "config/stm32_bridge.yaml"
    return LaunchDescription([
        DeclareLaunchArgument("device"),
        DeclareLaunchArgument("namespace", default_value="drc"),
        DeclareLaunchArgument("config", default_value=str(default)),
        Node(package="drc_hardware", executable="stm32_bridge_node",
             namespace=LaunchConfiguration("namespace"),
             parameters=[LaunchConfiguration("config"),
                         {"device": LaunchConfiguration("device")}]),
    ])
