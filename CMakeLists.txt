cmake_minimum_required(VERSION 3.10)
project(C++_PROJECT)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

file(GLOB_RECURSE SOURCES
    src/*.cpp
)
add_executable(server src/main.cpp)