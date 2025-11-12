cmake_minimum_required(VERSION 3.22.1)

project("native-processor")

# Set C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -frtti -fexceptions")

# Find OpenCV - path is set by build.gradle via -DOpenCV_DIR argument
find_package(OpenCV REQUIRED)

# Include directories
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${CMAKE_SOURCE_DIR})

# Add native library
add_library(
        native-processor
        SHARED
        native_processor.cpp
        frame_processor.cpp
)

# Link libraries
target_link_libraries(
        native-processor
        ${OpenCV_LIBS}
        android
        jnigraphics
        log
)
