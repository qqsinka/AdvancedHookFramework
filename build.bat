@echo off
chcp 65001 >nul
echo ╔════════════════════════════════════════════════════════╗
echo ║      Advanced Hook Framework - Build Script            ║
echo ║                   v1.0                                 ║
echo ╚════════════════════════════════════════════════════════╝
echo.

REM Проверка наличия Visual Studio
set "VS_PATH="
set "MSBUILD_PATH="

REM Поиск Visual Studio 2022
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
)

REM Поиск Visual Studio 2019
if "%MSBUILD_PATH%"=="" (
    if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\MSBuild\Current\Bin\MSBuild.exe" (
        set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\MSBuild\Current\Bin\MSBuild.exe"
    ) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" (
        set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe"
    ) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\MSBuild\Current\Bin\MSBuild.exe" (
        set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
    )
)

if "%MSBUILD_PATH%"=="" (
    echo [ERROR] Visual Studio не найдена!
    echo.
    echo Установите Visual Studio 2019 или 2022:
    echo https://visualstudio.microsoft.com/ru/downloads/
    echo.
    echo Или используйте CMake:
    echo   mkdir build
    echo   cd build
    echo   cmake .. -G "Visual Studio 17 2022" -A x64
    echo   cmake --build . --config Release
    echo.
    pause
    exit /b 1
)

echo [INFO] MSBuild найден: "%MSBUILD_PATH%"
echo.

REM Создание директории build
if not exist "build" mkdir build
cd build

echo [INFO] Генерация решения...
echo.

REM Генерация решения через vcxproj
echo Создание решения AdvancedHookFramework.sln...

REM Копирование или создание файлов проекта
if not exist "AdvancedHookFramework.sln" (
    echo [WARN] Файл решения не найден, создаём структуру...
    echo.
    echo Рекомендуется использовать CMake для генерации решения.
    echo.
)

REM Попытка сборки через MSBuild если решение существует
if exist "AdvancedHookFramework.sln" (
    echo [INFO] Сборка решения...
    "%MSBUILD_PATH%" AdvancedHookFramework.sln /p:Configuration=Release /p:Platform=x64 /m
) else (
    echo.
    echo ╔════════════════════════════════════════════════════════╗
    echo ║              Альтернативный вариант сборки             ║
    echo ╚════════════════════════════════════════════════════════╝
    echo.
    echo 1. Установите CMake: https://cmake.org/download/
    echo.
    echo 2. Выполните команды:
    echo    mkdir build
    echo    cd build
    echo    cmake .. -G "Visual Studio 17 2022" -A x64
    echo    cmake --build . --config Release
    echo.
    echo ИЛИ откройте проекты в Visual Studio вручную:
    echo    - EngineSim/EngineSim.vcxproj
    echo    - HookCore/HookCore.vcxproj
    echo    - CheatModule/CheatModule.vcxproj
    echo    - Injector/Injector.vcxproj
    echo.
)

cd ..
echo.
echo [INFO] Завершено.
pause
