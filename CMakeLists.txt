cmake_minimum_required(VERSION 3.21)
project(MUXVirtualDevice VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)

qt_add_executable(MUXVirtualDevice
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/ImageInspector.cpp
    src/ImageInspector.h
)

target_link_libraries(MUXVirtualDevice PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(MUXVirtualDevice PRIVATE /W4 /permissive-)
else()
    target_compile_options(MUXVirtualDevice PRIVATE -Wall -Wextra -Wpedantic)
endif()
