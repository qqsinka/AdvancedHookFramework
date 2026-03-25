# 🔥 Advanced Hook Framework

**Мощный фреймворк для хуков уровня production-ready**  
*Портфолио-проект для демонстрации навыков reverse engineering*

---

## 📋 Содержание

- [О проекте](#о-проекте)
- [Архитектура](#архитектура)
- [Возможности](#возможности)
- [Быстрый старт](#быстрый-старт)
- [Подробная документация](#подробная-документация)
- [Сравнение с MinHook](#сравнение-с-minhook)
- [Структура проекта](#структура-проекта)

---

## 🎯 О проекте

Это **полноценный фреймворк** для создания хуков в Windows-приложениях, который включает:

- ✅ **Pattern Scanner** — поиск функций по сигнатурам без экспорта
- ✅ **Trampoline Hook** — перехват с сохранением оригинальной функциональности
- ✅ **Hook Manager** — управление хуками (вкл/выкл/удаление)
- ✅ **Cheat Module** — готовые примеры (God Mode, Speed Hack, Overlay)
- ✅ **Injector** — загрузка DLL в процессы

**Уровень:** продвинутый (понимание ассемблера x64, работы памяти Windows)

---

## 🏗 Архитектура

```
┌─────────────────────────────────────────────────────────────┐
│                    Advanced Hook Framework                   │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐      │
│  │  EngineSim   │  │  HookCore    │  │ CheatModule  │      │
│  │  (игра)      │  │  (ядро)      │  │  (читы)     │      │
│  │              │  │              │  │              │      │
│  │ • Entity     │  │ • Pattern    │  │ • God Mode   │      │
│  │ • Component  │  │ • Trampoline │  │ • Speed Hack │      │
│  │ • Game Loop  │  │ • Manager    │  │ • Overlay    │      │
│  └──────────────┘  └──────────────┘  └──────────────┘      │
│                                                              │
│  ┌──────────────┐                                           │
│  │  Injector    │                                           │
│  │  (загрузка)  │                                           │
│  └──────────────┘                                           │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## ✨ Возможности

### Pattern Scanner
- Поиск по маскам типа `48 8B ?? ?? ?? 89`
- Поддержка wildcard (`??`)
- Сканирование модулей процесса
- Множественные совпадения

### Trampoline Hook
```
Оригинальная функция:
    [PROLOGUE][байт 1][байт 2][байт 3]...
           ↓ (JMP)
Hook функция:
    [ваш код]
    ↓ (CALL)
Gateway (трамплин):
    [байт 1][байт 2][байт 3]
    [JMP обратно в оригинал]
```

**Преимущества:**
- Сохранение оригинального кода
- Возможность вызова оригинала
- Включение/выключение без перезапуска

### Hook Manager
```cpp
auto& manager = HookManager::getInstance();

// Добавить хук
manager.addTrampolineHook("MyHook", targetFunc, hookFunc);

// Управление
manager.enableHook("MyHook");
manager.disableHook("MyHook");
manager.toggleHook("MyHook");

// Массовые операции
manager.enableAll();
manager.disableAll();
```

---

## 🚀 Быстрый старт

### Требования
- **Visual Studio 2022** (с поддержкой C++20)
- **CMake 3.20+**
- **Windows 10/11 x64**

### Сборка

```bash
# Клонирование
git clone <repository>
cd AdvancedHookFramework

# Создание build-директории
mkdir build && cd build

# Генерация решения
cmake .. -G "Visual Studio 17 2022" -A x64

# Сборка
cmake --build . --config Release
```

### Запуск

```bash
# 1. Запустите EngineSim (тестовый "движок")
.\Release\EngineSim.exe

# 2. В другом терминале сделайте инжект
.\Release\Injector.exe EngineSim.exe CheatModule.dll

# 3. Используйте горячие клавиши:
# F1 - God Mode
# F2 - Speed Hack  
# F3 - Render Overlay
# F4 - Все сразу
```

---

## 📚 Подробная документация

### Как работает Pattern Scanner

**Пример сигнатуры:** `48 8B ?? ?? ?? 89`

| Байт | Значение | Описание |
|------|----------|----------|
| `48` | `0x48` | REX.W (префикс для 64-бит) |
| `8B` | `0x8B` | MOV регистр, [память] |
| `??` | любой | Пропуск (wildcard) |
| `89` | `0x89` | MOV [память], регистр |

**Код:**
```cpp
auto& scanner = HookCore::PatternScanner::getInstance();

// Найти функцию по паттерну
auto result = scanner.findPattern(L"EngineSim.exe", "48 8B ?? ?? ?? 89");

if (result.valid()) {
    std::cout << "Найдено по адресу: " << result.address << std::endl;
}
```

### Как работает Trampoline Hook

**Шаг 1: Сохранение оригинальных байтов**
```
Оригинал:  48 89 5C 24 10 48 89 74 24 18 57 48 83 EC 20 ...
           └─────── сохранённые байты ───────┘
```

**Шаг 2: Создание Gateway**
```
Gateway (новая память):
  48 89 5C 24 10 48 89 74 24 18 57 48 83 EC 20
  JMP <оригинал + 14>  ← возврат в оригинал
```

**Шаг 3: Запись JMP в оригинал**
```
Оригинал:
  FF 25 00 00 00 00  <адрес хука>  ← абсолютный JMP
  90 90 90 90 90 90 90 90          ← NOP для заполнения
```

**Схема:**
```
┌─────────────────┐
│ Вызов функции   │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   Оригинал      │ ──JMP──┐
│ (перехвачен)    │        │
└─────────────────┘        │
                           │
                           ▼
                    ┌──────────────┐
                    │  Hook Func   │
                    │  (ваш код)   │
                    └──────┬───────┘
                           │
                           │ CALL
                           ▼
                    ┌──────────────┐
                    │   Gateway    │
                    │ (ориг. байты)│
                    └──────┬───────┘
                           │
                           │ JMP
                           ▼
                    ┌──────────────┐
                    │   Оригинал   │
                    │ (продолжение)│
                    └──────────────┘
```

### Управление хуками

**Включение/выключение:**
```cpp
// Включить хук
HookManager::getInstance().enableHook("MyHook");

// Выключить (восстановить оригинал)
HookManager::getInstance().disableHook("MyHook");

// Переключить
HookManager::getInstance().toggleHook("MyHook");
```

**RAII подход:**
```cpp
{
    ScopedHook hook("TempHook", targetFunc, hookFunc);
    hook.enable();
    
    // Хук активен в этой области видимости
    
} // Автоматическое удаление хука
```

---

## ⚖️ Сравнение с MinHook

| Характеристика | Собственная реализация | MinHook |
|---------------|----------------------|---------|
| Контроль | ✅ Полный | ⚠️ Ограниченный |
| Зависимости | ❌ Нет | ✅ Требуется |
| Размер | ~500 строк | Библиотека |
| Обучение | ✅ Глубокое | ⚠️ Поверхностное |
| Надёжность | ⚠️ Нужно тестировать | ✅ Проверено |
| Гибкость | ✅ Любая | ⚠️ Фиксированная |

**Рекомендация:**
- **Для обучения** — своя реализация (понимание машинного кода)
- **Для продакшена** — MinHook или своя + тщательные тесты

---

## 📁 Структура проекта

```
AdvancedHookFramework/
├── CMakeLists.txt              # Главный CMake
│
├── EngineSim/                  # Тестовый "движок"
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── Engine.h           # Основной класс движка
│   │   ├── Entity.h           # Система сущностей
│   │   └── Components.h       # Компоненты
│   └── src/
│       ├── Engine.cpp         # Game Loop
│       ├── Entity.cpp         # EntityManager
│       ├── Components.cpp     # Transform, Health, Movement
│       └── main.cpp           # Точка входа
│
├── HookCore/                   # Ядро хуков
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── HookCore.h         # Главный заголовок
│   │   ├── PatternScanner.h   # Поиск по сигнатурам
│   │   ├── TrampolineHook.h   # Трамплин-хуки
│   │   ├── HookManager.h      # Менеджер хуков
│   │   ├── MemoryProtection.h # Защита памяти
│   │   ├── HookTypes.h        # Общие типы
│   │   └── MinHookHook.h      # Обёртка MinHook
│   └── src/
│       ├── HookCore.cpp       # Инициализация
│       ├── PatternScanner.cpp # Реализация сканера
│       ├── TrampolineHook.cpp # Реализация хука
│       ├── HookManager.cpp    # Менеджер
│       ├── MemoryProtection.cpp # Memory utils
│       └── MinHookHook.cpp    # MinHook comparison
│
├── CheatModule/                # Чит-модуль
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── CheatModule.h      # Главный заголовок
│   │   ├── GodMode.h          # Бессмертие
│   │   ├── SpeedHack.h        # Ускорение
│   │   ├── RenderOverlay.h    # Оверлей
│   │   └── InputHandler.h     # Горячие клавиши
│   └── src/
│       ├── CheatModule.cpp    # Основная логика
│       ├── GodMode.cpp        # Перехват урона
│       ├── SpeedHack.cpp      # Множитель скорости
│       ├── RenderOverlay.cpp  # Отображение текста
│       └── InputHandler.cpp   # Обработка клавиш
│
├── Injector/                   # Инжектор DLL
│   ├── CMakeLists.txt
│   ├── include/
│   │   └── Injector.h         # Заголовок
│   └── src/
│       ├── Injector.cpp       # Логика инжекта
│       └── main.cpp           # CLI интерфейс
│
└── README.md                   # Эта документация
```

---

## 🔧 Технические детали

### x64 инструкции

**JMP relative (E9):**
```
E9 <rel32>
```
Смещение считается от адреса следующей инструкции.

**JMP absolute (FF 25):**
```
FF 25 00 00 00 00 <address64>
```
Абсолютный прыжок через память (14 байт).

**NOP заполнение:**
```
90 90 90 90 ...
```
Заполнение оставшихся байтов.

### Защита памяти

```cpp
// Изменение защиты
VirtualProtect(address, size, PAGE_EXECUTE_READWRITE, &oldProtection);

// Запись байтов
memcpy(address, data, size);

// Синхронизация кэша инструкций
FlushInstructionCache(GetCurrentProcess(), address, size);

// Восстановление защиты
VirtualProtect(address, size, oldProtection, &dummy);
```

---

## ⚠️ Дисклеймер

Этот проект создан **только для образовательных целей**.

Используйте полученные знания для:
- ✅ Reverse engineering собственных проектов
- ✅ Отладки и профилирования
- ✅ Изучения работы памяти Windows
- ✅ Понимания принципов работы античитов

**Не используйте** для:
- ❌ Читерства в онлайн-играх
- ❌ Нарушения работы чужих программ
- ❌ Обхода защиты без разрешения

---

## 📝 Лицензия

MIT License — используйте на своё усмотрение.

---

## 🤝 Вклад

Pull requests приветствуются! Особенно:
- Улучшения pattern scanner
- Оптимизации trampoline hook
- Новые примеры cheat modules

---

## 📧 Контакты

Вопросы и предложения — в Issues.

---

**Удачи в изучении hook framework! 🚀**
