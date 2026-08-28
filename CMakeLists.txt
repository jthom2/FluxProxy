cmake_minimum_required(VERSION 4.2)

project(FluxProxy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(fluxproxy
        src/main.cpp
)
