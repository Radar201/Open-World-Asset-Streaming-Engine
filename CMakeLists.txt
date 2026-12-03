cmake_minimum_required(VERSION 3.20)
project(OpenWorldAssetStreamingEngine VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENTIONS OFF)
add_executable(OpenWorldAssetStreamingEngine src/main.cpp)
target_include_directories(OpenWorldAssetStreamingEngine PRIVATE include)
target_compile_options(OpenWorldAssetStreamingEngine PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
)