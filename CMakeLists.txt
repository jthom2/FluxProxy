cmake_minimum_required(VERSION 4.2)

project(FluxProxy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(fluxproxy
        src/main.cpp
)

target_compile_features(fluxproxy PRIVATE cxx_std_23)

target_compile_options(fluxproxy PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
