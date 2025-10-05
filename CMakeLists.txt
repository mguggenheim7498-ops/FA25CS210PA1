cmake_minimum_required(VERSION 3.30)
project(FA25PA1)

set(CMAKE_CXX_STANDARD 20)

add_executable(FA25PA1 main.cpp LinkedList.cpp LinkedList.h)

find_package(glfw3 3.3 REQUIRED)
target_link_libraries(FA25PA1 PRIVATE glfw)
