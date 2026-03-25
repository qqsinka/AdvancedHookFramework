cmake_minimum_required(VERSION 3.20)
project(Injector VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Консольное приложение для инжекта DLL
add_executable(Injector
    src/main.cpp
    src/Injector.cpp
    include/Injector.h
)

target_include_directories(Injector PRIVATE include)
