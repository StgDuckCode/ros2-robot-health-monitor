import rclpy
from rclpy.node import Node
from sensor_msgs.msg import LaserScan


class FaultInjector(Node):
    def __init__(self):
        super().__init__('fault_injector')
        self.declare_parameter('mode', 'none')     # which fault to inject
        self.sub = self.create_subscription(LaserScan, '/scan', self.on_scan, 10)
        self.pub = self.create_publisher(LaserScan, '/scan_checked', 10)
        self.count = 0           # for "slow"
        self.frozen = None       # for "freeze"

    def on_scan(self, msg):
        mode = self.get_parameter('mode').value    # read every time, so it can change live
        self.count += 1

        if mode == 'none':
            self.pub.publish(msg)
        elif mode == 'drop':
            pass                                 # 1. what do you publish when dropping?
        elif mode == 'slow':
            if self.count % 2 == 0:                                # 2. publish only every 2nd message
                self.pub.publish(msg)
        elif mode == 'freeze':
            if self.frozen is None:
                self.frozen = msg
            self.pub.publish(self.frozen)                                    # 3. which message do you send?
        elif mode == 'zero':
            msg.ranges = [0.0] * len(msg.ranges)                       # 4. same length as before, all 0.0
            self.pub.publish(msg)
        if mode != 'freeze':
            self.frozen = None


def main():
    rclpy.init()
    rclpy.spin(FaultInjector())
    rclpy.shutdown()