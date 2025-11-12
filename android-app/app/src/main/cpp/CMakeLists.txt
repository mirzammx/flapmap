cmake_minimum_required(VERSION 3.22.1)

project("native-lib")

# Set C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# OpenCV SDK path - adjust this based on where OpenCV Android SDK is extracted
# Users should download OpenCV Android SDK and update this path
set(OpenCV_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../opencv-sdk/sdk/native/jni")

# Try to find OpenCV
find_package(OpenCV REQUIRED)

# Add native library
add_library(native-lib SHARED native-lib.cpp)

# Include directories
target_include_directories(native-lib PRIVATE
        ${OpenCV_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(native-lib
        ${OpenCV_LIBS}
        android
        log
)
