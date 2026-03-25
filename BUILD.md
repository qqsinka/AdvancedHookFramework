# 📦 Инструкция по сборке

## Требования

- **ОС:** Windows 10/11 x64
- **Компилятор:** MSVC (Visual Studio 2019/2022) или Clang для Windows
- **C++ стандарт:** C++20

---

## Способ 1: Visual Studio 2022 (рекомендуется)

### Шаг 1: Откройте решение

Дважды кликните на файл `AdvancedHookFramework.sln`

### Шаг 2: Выберите конфигурацию

В верхней панели выберите:
- **Configuration:** `Release`
- **Platform:** `x64`

### Шаг 3: Постройте решение

Нажмите `Ctrl+Shift+B` или меню `Build → Build Solution`

### Шаг 4: Найдите выходные файлы

Скомпилированные файлы будут в папке:
```
x64\Release\
├── EngineSim.exe
├── HookCore.dll
├── CheatModule.dll
└── Injector.exe
```

---

## Способ 2: CMake (кроссплатформенно)

### Шаг 1: Установите CMake

Скачайте с https://cmake.org/download/

### Шаг 2: Создайте build-директорию

```bash
cd D:\TESTHOOK2
mkdir build
cd build
```

### Шаг 3: Сгенерируйте решение

```bash
cmake .. -G "Visual Studio 17 2022" -A x64
```

### Шаг 4: Соберите проект

```bash
cmake --build . --config Release
```

---

## Способ 3: MSBuild (командная строка)

Если у вас установлена Visual Studio, но нет CMake:

```bash
cd D:\TESTHOOK2

# Для Visual Studio 2022
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" AdvancedHookFramework.sln /p:Configuration=Release /p:Platform=x64

# Для Visual Studio 2019
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\MSBuild\Current\Bin\MSBuild.exe" AdvancedHookFramework.sln /p:Configuration=Release /p:Platform=x64
```

---

## Способ 4: Clang CLI (для продвинутых)

### Сборка EngineSim

```bash
cl.exe /std:c++20 /EHsc /O2 /I EngineSim/include ^
     EngineSim/src/main.cpp EngineSim/src/Engine.cpp ^
     EngineSim/src/Entity.cpp EngineSim/src/Components.cpp ^
     /Fe:EngineSim.exe
```

### Сборка HookCore (DLL)

```bash
cl.exe /std:c++20 /EHsc /O2 /I HookCore/include /D HOOKCORE_EXPORTS /LD ^
     HookCore/src/HookCore.cpp HookCore/src/PatternScanner.cpp ^
     HookCore/src/TrampolineHook.cpp HookCore/src/HookManager.cpp ^
     HookCore/src/MemoryProtection.cpp ^
     /link /OUT:HookCore.dll psapi.lib
```

### Сборка Injector

```bash
cl.exe /std:c++20 /EHsc /O2 /I Injector/include ^
     Injector/src/main.cpp Injector/src/Injector.cpp ^
     /Fe:Injector.exe
```

---

## Проверка сборки

После успешной сборки проверьте:

```bash
dir x64\Release\*.exe
dir x64\Release\*.dll
```

Должны быть:
- `EngineSim.exe` (~100 KB)
- `HookCore.dll` (~50 KB)
- `CheatModule.dll` (~50 KB)
- `Injector.exe` (~50 KB)

---

## Возможные проблемы

### Ошибка: "Не найден v143 toolset"

**Решение:** Установите Visual Studio 2022 с компонентом "C++ Desktop Development"

### Ошибка: "C++20 features not available"

**Решение:** Обновите Visual Studio до последней версии

### Ошибка: "psapi.lib not found"

**Решение:** Установите Windows SDK через Visual Studio Installer

### Ошибка: "LNK1181: cannot open input file 'HookCore.lib'"

**Решение:** 
1. Сначала соберите HookCore
2. Затем соберите CheatModule
3. Или соберите всё решение сразу

---

## Запуск

### 1. Запустите EngineSim (тестовый "движок")

```bash
cd x64\Release
.\EngineSim.exe
```

Вы увидите:
```
╔════════════════════════════════════════╗
║   EngineSim v1.0 - Mini Game Engine    ║
║   Для тестирования Hook Framework       ║
╚════════════════════════════════════════╝

[Engine] Инициализация движка...
[Engine] Создано сущностей: 3
[Engine] Запуск игрового цикла...
```

### 2. Сделайте инжект CheatModule

В **другом терминале**:

```bash
cd x64\Release
.\Injector.exe EngineSim.exe CheatModule.dll
```

### 3. Используйте горячие клавиши

- **F1** - God Mode (бессмертие)
- **F2** - Speed Hack (ускорение)
- **F3** - Render Overlay (отображение статуса)
- **F4** - Включить/выключить всё

---

## Отладка

### Сборка Debug-версии

```bash
cmake --build . --config Debug
```

Или выберите `Debug` в Visual Studio.

### Логи

Все модули выводят логи в консоль с префиксами:
- `[Engine]` - движок
- `[HookCore]` - ядро хуков
- `[CheatModule]` - читы
- `[Injector]` - инжектор

---

## Удаление

Просто удалите папку `build` и `x64`:

```bash
rmdir /s build
rmdir /s x64
```

---

**Готово!** 🎉

Теперь у вас есть рабочий Advanced Hook Framework.
