"""Run only on a private ROS domain. No physical serial device is opened."""
import os
import pty
import signal
import subprocess
import sys
import time
import tty

import rclpy
from drc_interfaces.msg import (ChassisFeedback, DriveCommand, LinkStatus,
                                MechanismCommand, MechanismStatus, MotorFeedback,
                                RobotStatus)
from std_srvs.srv import Trigger


def run():
    master, slave = pty.openpty()
    tty.setraw(slave)
    node = rclpy.create_node("test_peer")
    mock = subprocess.Popen([sys.argv[2], str(master)], pass_fds=(master,))
    bridge = subprocess.Popen([
        sys.argv[1], "--ros-args", "-p", "device:=" + os.ttyname(slave),
        "-p", "safety_profile:=mock", "-p", "motion_limits:=[1000,1000,1500]",
        "-p", "enabled_mechanisms:=[pump]"])
    received = {}
    try:
        for name, typ in [('link_status', LinkStatus), ('robot_status', RobotStatus),
                          ('chassis_feedback', ChassisFeedback),
                          ('motor_feedback', MotorFeedback),
                          ('mechanism_status', MechanismStatus)]:
            node.create_subscription(typ, name, lambda msg, k=name: received.update({k: msg}),
                                     rclpy.qos.qos_profile_sensor_data)
        drive = node.create_publisher(DriveCommand, 'drive_command', 1)
        mechanism = node.create_publisher(MechanismCommand, 'mechanism_command', 1)
        arm = node.create_client(Trigger, 'request_arm')
        stop = node.create_client(Trigger, 'request_stop')
        seq = 0
        next_pub = 0
        moving = False
        streaming = True

        def wait(condition, timeout=4, expect_mock=True):
            nonlocal seq, next_pub
            until = time.monotonic() + timeout
            while time.monotonic() < until:
                assert bridge.poll() is None and (not expect_mock or mock.poll() is None)
                if streaming and time.monotonic() >= next_pub:
                    seq += 1
                    next_pub = time.monotonic() + .018
                    a = DriveCommand(sequence=seq, timeout_ms=80, vx=.3 if moving else 0.)
                    b = MechanismCommand(sequence=seq, timeout_ms=80, pump=1 if moving else 2)
                    a.header.stamp = b.header.stamp = node.get_clock().now().to_msg()
                    drive.publish(a)
                    mechanism.publish(b)
                rclpy.spin_once(node, timeout_sec=.002)
                if condition():
                    return
            raise AssertionError(str(received))

        wait(lambda: len(received) == 5 and arm.service_is_ready() and
             stop.service_is_ready() and drive.get_subscription_count() and
             mechanism.get_subscription_count() and received['robot_status'].communication_ok)
        for attempt in range(2):
            moving = False
            streaming = True
            ready = time.monotonic() + .2
            wait(lambda: time.monotonic() > ready and received['link_status'].state == 1)
            request = arm.call_async(Trigger.Request())
            wait(request.done)
            assert request.result().success
            wait(lambda: received['link_status'].state == 3)
            moving = True
            wait(lambda: abs(received['chassis_feedback'].vx - .3) < .001 and
                 received['mechanism_status'].pump_state == 1 and
                 received['motor_feedback'].motor_rpm[0] > 0)
            if attempt == 0:
                request = stop.call_async(Trigger.Request())
                wait(request.done)
                assert request.result().success
            else:
                streaming = False
            wait(lambda: received['link_status'].state == 1 and
                 received['chassis_feedback'].vx == 0.0)
        mock.terminate()
        mock.wait()
        wait(lambda: not received["robot_status"].communication_ok, expect_mock=False)
    finally:
        for process in (bridge, mock):
            if process.poll() is None:
                process.send_signal(signal.SIGINT)
                try:
                    process.wait(2)
                except subprocess.TimeoutExpired:
                    process.kill()
                    process.wait()
        node.destroy_node()
        os.close(master)
        os.close(slave)


if __name__ == '__main__':
    rclpy.init()
    try:
        run()
    finally:
        rclpy.try_shutdown()
