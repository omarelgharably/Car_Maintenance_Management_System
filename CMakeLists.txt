cmake_minimum_required(VERSION 3.20)
project(CarMaintenanceCenter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Each class lives in a single .h file; main.cpp includes them.
add_executable(CarMaintenanceCenter main.cpp)
