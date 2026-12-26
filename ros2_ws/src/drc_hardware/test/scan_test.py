"""Synthetic LaserScan integration check. Run in a private ROS domain."""
import math
import signal
import subprocess
import sys
import time

import rclpy
from diagnostic_msgs.msg import DiagnosticArray, DiagnosticStatus
from geometry_msgs.msg import PointStamped
from sensor_msgs.msg import LaserScan


def run():
    node = rclpy.create_node("synthetic_scan_test")
    monitor = subprocess.Popen([sys.argv[1]])
    points, states = [], []
    node.create_subscription(PointStamped, "drc/nearest_return", points.append, 1)
    node.create_subscription(DiagnosticArray, "diagnostics", states.append, 1)
    pub = node.create_publisher(LaserScan, "scan", rclpy.qos.qos_profile_sensor_data)
    scan = LaserScan(angle_min=-1., angle_increment=.5, range_min=.28,
                     range_max=16., scan_time=.1,
                     ranges=[math.nan, math.inf, 1.5, 3., 0., 30.])
    scan.header.frame_id = "laser_frame"

    def wait(level, publish):
        deadline = time.monotonic() + 4.
        next_send = 0.
        states.clear()
        while time.monotonic() < deadline:
            assert monitor.poll() is None
            if publish and time.monotonic() > next_send:
                scan.header.stamp = node.get_clock().now().to_msg()
                pub.publish(scan)
                next_send = time.monotonic() + .1
            rclpy.spin_once(node, timeout_sec=.01)
            if states and states[-1].status[0].level == level:
                if level != DiagnosticStatus.OK or points:
                    return
        raise AssertionError(states[-1:] or "no diagnostics")

    try:
        wait(DiagnosticStatus.OK, True)
        assert points[-1].point.x == 1.5 and points[-1].point.y == 0.
        assert points[-1].header.frame_id == "laser_frame"
        scan.ranges = [0., math.nan, math.inf]
        wait(DiagnosticStatus.WARN, True)
        wait(DiagnosticStatus.STALE, False)
    finally:
        monitor.send_signal(signal.SIGINT)
        monitor.wait(timeout=3)
        node.destroy_node()


if __name__ == "__main__":
    rclpy.init()
    try:
        run()
    finally:
        rclpy.try_shutdown()
