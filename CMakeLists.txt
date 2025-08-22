cmake_minimum_required(VERSION 3.10)
project(secret_sharing)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(Boost REQUIRED)

# Include directories
include_directories(include)

# Add executable
add_executable(secret src/main.cpp)

# Link libraries
target_link_libraries(secret ${Boost_LIBRARIES})

# If on Windows, might need to link additional libraries
if(WIN32)
    target_link_libraries(secret ws2_32)
endif()