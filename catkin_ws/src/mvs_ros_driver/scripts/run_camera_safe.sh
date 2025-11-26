#!/bin/bash

# Safe camera driver launcher script
# This script helps avoid OpenCV version conflicts and memory issues

# Set library path to prefer system OpenCV 4.2
export LD_LIBRARY_PATH="/lib/aarch64-linux-gnu:/usr/lib/aarch64-linux-gnu:$LD_LIBRARY_PATH"

# Set memory allocation options for better stability
export MALLOC_CHECK_=1
export MALLOC_PERTURB_=1

# Ensure proper cleanup on exit
cleanup() {
    echo "Cleaning up camera driver..."
    # Kill any remaining camera processes
    pkill -f grabImgWithTrigger
    exit 0
}

trap cleanup SIGINT SIGTERM

# Check if config file exists
CONFIG_FILE="$1"
if [ -z "$CONFIG_FILE" ] || [ ! -f "$CONFIG_FILE" ]; then
    echo "Usage: $0 <config_file>"
    echo "Config file not found: $CONFIG_FILE"
    exit 1
fi

# Check if camera device is available
if ! lsusb | grep -q "1e10:4000"; then
    echo "Warning: MVS camera device not found. Please check USB connection."
fi

# Run the camera driver with proper error handling
echo "Starting MVS camera driver with config: $CONFIG_FILE"
DRIVER_PATH="$( rospack find mvs_ros_driver )/../devel/lib/mvs_ros_driver/grabImgWithTrigger"
if [ ! -f "$DRIVER_PATH" ]; then
    echo "Driver not found at: $DRIVER_PATH"
    echo "Trying alternative path..."
    DRIVER_PATH="/home/jetson/mvs_ros_driver/devel/lib/mvs_ros_driver/grabImgWithTrigger"
fi
exec "$DRIVER_PATH" "$CONFIG_FILE"
