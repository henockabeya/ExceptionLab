cmake_minimum_required(VERSION 4.3)
project(ExceptionLab)

set(CMAKE_CXX_STANDARD 20)

add_executable(ExceptionLab main.cpp
        Exceptions.h
        Exceptions.cpp
        GeometryUtils.cpp
        FileUtils.h
        GeometryUtils.h
        FileUtils.cpp)
