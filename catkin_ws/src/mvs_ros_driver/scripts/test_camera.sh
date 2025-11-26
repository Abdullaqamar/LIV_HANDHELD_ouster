#!/bin/bash

# Test script for MVS camera driver
echo "Testing MVS camera driver..."

# Check if ROS is running
if ! pgrep -x "roscore" > /dev/null; then
    echo "Starting roscore..."
    roscore &
    ROSCORE_PID=$!
    sleep 3
else
    echo "ROS master is already running"
    ROSCORE_PID=""
fi

# Source the workspace
source devel/setup.bash

# Test the camera driver
echo "Testing camera driver for 10 seconds..."
timeout 10s roslaunch mvs_ros_driver mvs_camera_trigger_safe.launch use_rviz:=false

# Check if any images were published
echo "Checking if images were published..."
rostopic echo -n1 /left_camera/image/header --timeout=5

# Cleanup
if [ ! -z "$ROSCORE_PID" ]; then
    echo "Stopping roscore..."
    kill $ROSCORE_PID
fi

echo "Test completed."
