cmake_minimum_required(VERSION 3.0.2)
project(mvs_ros_driver)
set(cv_bridge_DIR /usr/local/share/cv_bridge/cmake)

add_compile_options(-std=c++14)

# Detect architecture-specific MVS lib subfolder
if(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "aarch64")
  set(MVS_ARCH_DIR aarch64)
  message(STATUS "Running on aarch64")
elseif(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "x86_64")
  set(MVS_ARCH_DIR 64)
  message(STATUS "Running on x86_64")
else()
  set(MVS_ARCH_DIR 64)
  message(WARNING "Unknown architecture: ${CMAKE_HOST_SYSTEM_PROCESSOR}. Assuming lib/64 for MVS.")
endif()

# Locate Hikrobot MVS SDK (headers + libs)
# Priority: explicit CMake option MVS_ROOT -> env MVS_SDK_PATH -> default /opt/MVS
set(MVS_ROOT_HINT "$ENV{MVS_SDK_PATH}")
set(MVS_ROOT 
    
    CACHE PATH "Root directory of Hikrobot MVS SDK (contains include/ and lib/)"
)
if(NOT MVS_ROOT)
  if(MVS_ROOT_HINT)
    set(MVS_ROOT ${MVS_ROOT_HINT})
  else()
    set(MVS_ROOT /opt/MVS)
  endif()
endif()

find_path(MVS_INCLUDE_DIR
  NAMES MvCameraControl.h
  HINTS ${MVS_ROOT}/include
)

find_library(MVS_CAMERA_LIB
  NAMES MvCameraControl
  HINTS ${MVS_ROOT}/lib/${MVS_ARCH_DIR}
)

if(NOT MVS_INCLUDE_DIR OR NOT MVS_CAMERA_LIB)
  message(FATAL_ERROR "Could not find Hikrobot MVS SDK. Set MVS_ROOT or env MVS_SDK_PATH to the SDK root (expected include/ and lib/${MVS_ARCH_DIR}). Currently MVS_ROOT='${MVS_ROOT}'.")
else()
  message(STATUS "Found MVS headers: ${MVS_INCLUDE_DIR}")
  message(STATUS "Found MVS library: ${MVS_CAMERA_LIB}")
endif()

set(MVS_LIB_DIR ${MVS_ROOT}/lib/${MVS_ARCH_DIR})
set(MVS_BIN_DIR ${MVS_ROOT}/bin)

find_package(catkin REQUIRED COMPONENTS
  cv_bridge
  image_transport
  roscpp
  rospy
  sensor_msgs
  std_msgs
  rosbag
)
find_package(OpenCV REQUIRED)
find_package(PCL REQUIRED)

catkin_package(
 CATKIN_DEPENDS roscpp rospy std_msgs
)

include_directories(
  ${MVS_INCLUDE_DIR}
  ${catkin_INCLUDE_DIRS}
  ${OpenCV_INCLUDE_DIRS}
  ${PCL_INCLUDE_DIRS}
)

link_directories(
  ${catkin_LIB_DIRS}
)

add_executable(grabImgWithTrigger src/grab_trigger.cpp)

target_link_libraries(
  grabImgWithTrigger
  ${catkin_LIBRARIES}
  ${OpenCV_LIBRARIES}
  ${MVS_CAMERA_LIB}
  pthread
)

# Limit dynamic loader search path to this binary, not global env.
set_target_properties(grabImgWithTrigger PROPERTIES
  BUILD_RPATH "${MVS_LIB_DIR};${MVS_BIN_DIR}"
  INSTALL_RPATH "${MVS_LIB_DIR};${MVS_BIN_DIR}"
)
