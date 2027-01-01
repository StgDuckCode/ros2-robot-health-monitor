# ros2-robot-hea# ROS 2 Robot Health Monitor
A C++ ROS 2 node that detects sensor faults (dropped, stale or out-of-range data) on a simulated TurtleBot 4, with Python fault injection and automated tests.

**Stack:** ROS 2 Humble, Gazebo Fortress, Ubuntu 22.04, C++, Python

## Status
🚧 Work in progress

## Normal topic rates
| Topic | Rate (Hz) | Normal range (Hz) |
|-------|-----------|--------------|
| /scan | 2.591 | 1.03 -4.44  |
| /imu  |  |  | DATA NOT AVAILABLE
| /odom | 2.100 | 1.14 - 4.33 |lth-monitor

cd ~/ros2-robot-health-monitor
colcon build --packages-select health_monitor
source install/setup.bash
ros2 run health_monitor sensor_watcher

ros2 launch turtlebot4_ignition_bringup turtlebot4_ignition.launch.py
