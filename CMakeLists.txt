cmake_minimum_required(VERSION 4.0)
project(laba2)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(laba2
        input.cc
        input.h
        main.cc
        print.h
        solutions.cc
        solutions.h
        tasks.cc
        tasks.h)
