cmake_minimum_required(VERSION 3.10)
project(ECG_Processing)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

# Include directories
include_directories(src)

# Source files
set(SOURCES
    src/main.cpp
    src/preprocessing.cpp
    src/qrs_detection.cpp
    src/feature_extraction.cpp
    src/classification.cpp
    src/threading_manager.cpp
)

# Executable
add_executable(ecg_processor ${SOURCES})

# Link libraries
# On Windows with MSVC, pthread might not be available directly or needed in the same way if using std::thread
# However, for MinGW or Linux it is needed.
if(UNIX)
    target_link_libraries(ecg_processor pthread)
endif()
