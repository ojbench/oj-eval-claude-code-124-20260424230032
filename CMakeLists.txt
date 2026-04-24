cmake_minimum_required(VERSION 3.10)
project(train_seat_reservation CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(code main.cpp)

# Enable optimization
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -Wall -Wextra -std=c++17")

# For large data sets
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=native")

# Disable debugging symbols in release
set(CMAKE_BUILD_TYPE Release)