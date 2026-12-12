cmake_minimum_required(VERSION 3.21)
project(SAA_PHENIOX_CLOTHES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.3 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(SAA_PHENIOX_CLOTHES main.cpp
        GarmentViewport.h)

target_link_libraries(SAA_PHENIOX_CLOTHES PRIVATE Qt6::Widgets)