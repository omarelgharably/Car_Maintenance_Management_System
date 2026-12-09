cmake_minimum_required(VERSION 3.20)
project(CarMaintenanceCenter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CarMaintenanceCenter
        main.cpp
        Product.cpp
        Customer.cpp
        Admin.cpp
        OrderItem.cpp
        Order.cpp
        FileManager.cpp
        MaintenanceCenter.cpp
        InputUtils.cpp
)
