#!/bin/bash
systemd-run --unit=lidar_unico --no-block su - sanas -c "sleep 4 && source /opt/ros/humble/setup.bash && source /home/sanas/Dron_ws/install/setup.bash && ros2 launch lidar launch.py > /home/sanas/Dron_ws/lidar_background.log 2>&1"
