cmake_minimum_required(VERSION 3.20)
project(EngineSim VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исполняемый файл (симуляция игры)
add_executable(EngineSim
    src/main.cpp
    src/Engine.cpp
    src/Entity.cpp
    src/Components.cpp
    include/Engine.h
    include/Entity.h
    include/Components.h
)

target_include_directories(EngineSim PRIVATE include)

# Отключаем консоль для релиза (опционально)
# set_target_properties(EngineSim PROPERTIES WIN32_EXECUTABLE TRUE)
