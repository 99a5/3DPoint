cmake_minimum_required(VERSION 3.16)

project(PointCloudLabelDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets OpenGL)

add_executable(PointCloudLabelDemo
    src/Annotation.h
    src/MainWindow.cpp
    src/MainWindow.h
    src/PointCloudWidget.cpp
    src/PointCloudWidget.h
    src/main.cpp
)

target_link_libraries(PointCloudLabelDemo PRIVATE
    Qt5::Widgets
    Qt5::OpenGL
)
