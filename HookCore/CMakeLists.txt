cmake_minimum_required(VERSION 3.20)
project(HookCore VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# DLL библиотека ядра хуков
add_library(HookCore SHARED
    src/HookCore.cpp
    src/PatternScanner.cpp
    src/TrampolineHook.cpp
    src/HookManager.cpp
    src/MemoryProtection.cpp
    include/HookCore.h
    include/PatternScanner.h
    include/TrampolineHook.h
    include/HookManager.h
    include/MemoryProtection.h
    include/HookTypes.h
)

target_include_directories(HookCore PRIVATE include)

# Определение экспорта для DLL
target_compile_definitions(HookCore PRIVATE HOOKCORE_EXPORTS)

# MinHook для сравнения (подключаем как подмодуль или систему)
# Для начала без внешней зависимости - только своя реализация
