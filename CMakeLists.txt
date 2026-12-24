cmake_minimum_required(VERSION 3.16)
project(lr5_map_generator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(map_generator
    src/main.cpp
    src/PerlinNoise.cpp
    src/WorldMap.cpp
    src/MapRenderer.cpp
)
target_include_directories(map_generator PRIVATE include)

if(MSVC)
    target_compile_options(map_generator PRIVATE /W4)
else()
    target_compile_options(map_generator PRIVATE -Wall -Wextra -Wpedantic)
endif()
