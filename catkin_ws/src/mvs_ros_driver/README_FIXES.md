# MVS Camera Driver Fixes

This document describes the fixes applied to resolve segmentation faults and stability issues with the MVS camera driver.

## Issues Fixed

### 1. Memory Management Issues
- **Problem**: Raw pointers and manual memory allocation causing memory leaks and segfaults
- **Solution**: Replaced with smart pointers (`std::unique_ptr`) for automatic memory management
- **Files**: `src/grab_trigger.cpp`

### 2. Thread Safety Issues
- **Problem**: Non-atomic global variables causing race conditions
- **Solution**: Used `std::atomic<bool>` for thread-safe exit flag
- **Files**: `src/grab_trigger.cpp`

### 3. OpenCV Version Conflicts
- **Problem**: Multiple OpenCV versions (4.2 and 4.5) being linked simultaneously
- **Solution**: 
  - Fixed CMakeLists.txt to use `${OpenCV_LIBRARIES}` instead of `${OpenCV_LIBS}`
  - Created wrapper script with proper library path ordering
- **Files**: `CMakeLists.txt`, `scripts/run_camera_safe.sh`

### 4. Improper Error Handling
- **Problem**: Missing null pointer checks and exception handling
- **Solution**: Added proper null checks and try-catch blocks
- **Files**: `src/grab_trigger.cpp`

### 5. Image Data Corruption
- **Problem**: Direct use of camera buffer causing memory corruption
- **Solution**: Copy image data to new cv::Mat to avoid buffer issues
- **Files**: `src/grab_trigger.cpp`

## Usage

### Safe Launch (Recommended)
```bash
# Source the workspace
source devel/setup.bash

# Launch with the safe wrapper
roslaunch mvs_ros_driver mvs_camera_trigger_safe.launch
```

### Test the Camera
```bash
# Run the test script
./src/mvs_ros_driver/scripts/test_camera.sh
```

### Manual Launch
```bash
# If you need to run manually
./src/mvs_ros_driver/scripts/run_camera_safe.sh /path/to/config.yaml
```

## Troubleshooting

### Camera Not Detected
1. Check USB connection: `lsusb | grep 1e10`
2. Check camera permissions: `ls -l /dev/bus/usb/`
3. Try different USB port

### Still Getting Segfaults
1. Check system memory: `free -h`
2. Check for other processes using the camera: `lsof | grep video`
3. Try reducing image scale in config file

### OpenCV Conflicts
1. Check linked libraries: `ldd devel/lib/mvs_ros_driver/grabImgWithTrigger | grep opencv`
2. Use the wrapper script which sets proper library paths

### Performance Issues
1. Reduce image_scale in config file (try 0.25 or 0.5)
2. Disable trigger mode if not needed (set TriggerEnable: 0)
3. Adjust exposure settings

## Configuration

Key parameters in `config/left_camera_trigger.yaml`:

```yaml
# Reduce for better performance
image_scale: 0.5

# Disable if external trigger not needed  
TriggerEnable: 0

# Adjust for lighting conditions
ExposureTime: 5000
GainAuto: 2
```

## Changes Made

1. **grab_trigger.cpp**:
   - Added atomic exit flag
   - Smart pointer memory management
   - Improved error handling
   - Image data copying for safety

2. **CMakeLists.txt**:
   - Fixed OpenCV linking
   - Added pthread explicitly

3. **Launch files**:
   - Disabled automatic respawn
   - Added environment variables
   - Created safe launch variant

4. **Scripts**:
   - Safe wrapper script
   - Test script
   - Proper cleanup handling
