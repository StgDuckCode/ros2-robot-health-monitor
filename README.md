# ros2-robot-hea# ROS 2 Robot Health Monitor
A C++ ROS 2 node that detects sensor faults (dropped, stale or out-of-range data) on a simulated TurtleBot 4, with Python fault injection and automated tests.

**Stack:** ROS 2 Humble, Gazebo Fortress, Ubuntu 22.04, C++, Python

## Status
🚧 Work in progress

## Normal topic rates
| Topic | Rate (Hz) | Normal range |
|-------|-----------|--------------|
| /scan | 2.591 | 0.225 - 0.965 |
| /imu  |  |  | DATA NOT AVAILABLE
| /odom | 2.1 | 0.231 - 0.876 |lth-monitor
