cmake_minimum_required(VERSION 3.20)
project(CheatModule VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# DLL библиотека чит-модуля
add_library(CheatModule SHARED
    src/CheatModule.cpp
    src/GodMode.cpp
    src/SpeedHack.cpp
    src/RenderOverlay.cpp
    src/InputHandler.cpp
    src/DllMain.cpp
    include/CheatModule.h
    include/GodMode.h
    include/SpeedHack.h
    include/RenderOverlay.h
    include/InputHandler.h
)

target_include_directories(CheatModule PRIVATE include)
target_link_libraries(CheatModule PRIVATE HookCore)
