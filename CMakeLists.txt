cmake_minimum_required(VERSION 4.2)
project(plugin_api)

set(CMAKE_CXX_STANDARD 17)

add_library(plugin_api SHARED library.cpp)
