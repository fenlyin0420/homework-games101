cmake_minimum_required (VERSION 3.10)
project (Transformation)

set(Eigen3_Include "E:\\Eigen3\\include")
include_directories(${Eigen3_Include})

add_executable (Transformation main.cpp)
