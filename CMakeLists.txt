cmake_minimum_required(VERSION 3.20)
project(OpenWorldAssetStreamingEngine VERSION 0.1.0 LANGUAGES CXX)
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(OpenWorldAssetStreamingEngine src/main.cpp src/world.cpp src/chunk.cpp src/worldposition.cpp src/chunkposition.cpp src/player.cpp src/asset.cpp)
target_include_directories(OpenWorldAssetStreamingEngine PRIVATE include)
if(MSVC)
    target_compile_options(OpenWorldAssetStreamingEngine PRIVATE /W4)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(OpenWorldAssetStreamingEngine PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
    )
endif()    