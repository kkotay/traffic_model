cmake_minimum_required(VERSION 3.0)
project(testovoe2)

set(CMAKE_CXX_STANDARD 20)

add_executable(traffic_model
        src/main.cpp
        src/UModel.cpp
        src/PoiModel.cpp
)

target_include_directories(traffic_model PRIVATE src)