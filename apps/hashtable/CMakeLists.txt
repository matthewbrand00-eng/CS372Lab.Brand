
cmake_minimum_required(VERSION 3.16)

project(hashtable LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hashtable main.cpp)

target_include_directories(
    hashtable PRIVATE ../../include
)
