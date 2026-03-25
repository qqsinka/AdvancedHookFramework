cmake_minimum_required(VERSION 3.20)
project(AdvancedHookFramework VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Только x64
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Этот проект поддерживает только x64 архитектуру")
endif()

# Позиционно-независимый код для DLL
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Подпроекты
add_subdirectory(EngineSim)
add_subdirectory(HookCore)
add_subdirectory(CheatModule)
add_subdirectory(Injector)

# Решение для IDE
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Injector)
