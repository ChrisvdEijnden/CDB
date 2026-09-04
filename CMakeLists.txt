cmake_minimum_required(VERSION 3.20)

project(CDB)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CDB
        src/main.cpp
)

target_include_directories(CDB PRIVATE
        include
)

target_compile_options(CDB PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)