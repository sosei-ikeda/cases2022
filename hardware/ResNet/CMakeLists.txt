cmake_minimum_required(VERSION 3.20)
project(ResNet)

set(CMAKE_CXX_STANDARD 14)

add_executable(ResNet sim.cpp resnet.cpp)

include_directories(C:/include)
include_directories(C:/CLionProjects/CASES/ResNet)