# 📚 Documentation Index

**Полное оглавление документации проекта**

---

## 🚀 Быстрый старт

Начни здесь, если хочешь быстро запустить проект:

1. **[QUICKSTART.md](../QUICKSTART.md)** — запуск за 5 минут
2. **[BUILD.md](../BUILD.md)** — подробная инструкция по сборке
3. **[README.md](../README.md)** — основная документация

---

## 📖 Основная документация

### Для пользователей

| Документ | Описание | Для кого |
|----------|----------|----------|
| [README.md](../README.md) | Обзор проекта, возможности, примеры | Все |
| [QUICKSTART.md](../QUICKSTART.md) | Быстрый запуск | Новички |
| [BUILD.md](../BUILD.md) | Сборка и настройка | Разработчики |
| [LICENSE](../LICENSE) | Лицензия и дисклеймер | Юристы 😄 |

### Для контрибьюторов

| Документ | Описание | Для кого |
|----------|----------|----------|
| [CONTRIBUTING.md](../CONTRIBUTING.md) | Как внести вклад | Контрибьюторы |
| [docs/Project_Checklist.md](Project_Checklist.md) | Критерии готовности | Мейнтейнеры |
| [docs/Project_Overview.md](Project_Overview.md) | Обзор проекта | Все |

---

## 📚 Технические документы

### Архитектура

**[docs/Architecture.md](Architecture.md)**
- Общая схема проекта
- Взаимодействие компонентов
- Жизненный цикл хука
- Диаграммы последовательностей

**Для кого:** Архитекторы, разработчики

---

### x64 Hooking Guide

**[docs/x64_Hooking_Guide.md](x64_Hooking_Guide.md)**
- Особенности x64 архитектуры
- Calling convention (Microsoft)
- RIP-relative addressing
- Проблемы и решения
- Практические примеры

**Для кого:** Reverse engineers, low-level разработчики

**Содержание:**
```
1. Особенности x64
   • Calling Convention
   • Регистры (volatile/non-volatile)
   • Выравнивание стека

2. Критические проблемы
   • JMP rel32 ограничен (±2GB)
   • RIP-relative инструкции
   • Минимальный размер hook

3. Практические примеры
   • Безопасный JMP
   • Копирование с RIP-fix
   • Поиск границы инструкций

4. Диагностика
   • Частые ошибки
   • Методы отладки
```

---

### Project Checklist

**[docs/Project_Checklist.md](Project_Checklist.md)**
- Критерии готовности
- Чеклист функциональности
- Требования к качеству
- Приоритеты развития

**Для кого:** Мейнтейнеры, QA

---

### Project Overview

**[docs/Project_Overview.md](Project_Overview.md)**
- Назначение проекта
- Ключевые особенности
- Сценарии использования
- Roadmap
- Метрики

**Для кого:** Все участники

---

## 🏗 Модульная документация

### EngineSim

**Назначение:** Тестовый движок для демонстрации хуков

**Файлы:**
- `EngineSim/include/Engine.h` — основной класс
- `EngineSim/include/Entity.h` — система сущностей
- `EngineSim/include/Components.h` — компоненты

**Документация:**
- Game Loop: Input → Update → Physics → Render
- Entity Component System (ECS)
- Скрытые функции для хуков

---

### HookCore

**Назначение:** Ядро hook framework

**Файлы:**
- `HookCore/include/HookCore.h` — главный заголовок
- `HookCore/include/PatternScanner.h` — поиск паттернов
- `HookCore/include/TrampolineHook.h` — трамплин-хуки
- `HookCore/include/HookManager.h` — управление
- `HookCore/include/MemoryProtection.h` — защита памяти
- `HookCore/include/HookTypes.h` — типы
- `HookCore/include/MinHookHook.h` — сравнение с MinHook

**Ключевые классы:**

```cpp
// Pattern Scanner
class PatternScanner {
    FoundAddress findPattern(module, pattern);
    std::vector<void*> findAll(module, pattern);
};

// Trampoline Hook
class TrampolineHook {
    HookResult install();
    bool enable();
    bool disable();
    void* getGateway();
};

// Hook Manager
class HookManager {
    bool addTrampolineHook(name, target, hook);
    bool enableHook(name);
    bool disableHook(name);
    bool toggleHook(name);
};
```

---

### CheatModule

**Назначение:** Примеры читов на практике

**Файлы:**
- `CheatModule/include/CheatModule.h` — главный заголовок
- `CheatModule/include/GodMode.h` — бессмертие
- `CheatModule/include/SpeedHack.h` — ускорение
- `CheatModule/include/RenderOverlay.h` — оверлей
- `CheatModule/include/InputHandler.h` — ввод

**Функциональность:**
- God Mode (F1) — игнор урона
- Speed Hack (F2) — множитель скорости
- Render Overlay (F3) — отображение статуса
- Toggle All (F4) — всё сразу

---

### Injector

**Назначение:** Загрузка DLL в процессы

**Файлы:**
- `Injector/include/Injector.h` — заголовок
- `Injector/src/Injector.cpp` — реализация
- `Injector/src/main.cpp` — CLI

**Команды:**
```bash
Injector <process> <dll>           # Инжект
Injector --wait <process> <dll>    # Ждать процесс
Injector --list <process>          # Список PID
Injector --help                    # Справка
```

---

## 🎓 Образовательные материалы

### Основы

1. **Как работает Pattern Scanner**
   - Парсинг сигнатур
   - Wildcard маски
   - Сканирование памяти

2. **Как работает Trampoline Hook**
   - Сохранение оригинала
   - Создание gateway
   - Запись JMP

3. **x64 нюансы**
   - Calling convention
   - RIP-relative addressing
   - JMP rel32 ограничения

### Продвинутые темы

1. **Обработка RIP-relative инструкций**
   - Детекция
   - Корректировка смещений
   - Копирование в gateway

2. **Безопасность хуков**
   - RAII для памяти
   - FlushInstructionCache
   - Thread safety

3. **Оптимизация**
   - Минимизация overhead
   - Кэширование результатов
   - Batch операции

---

## 🔧 Инструменты

### Сборка

- **CMake** — кроссплатформенная генерация
- **Visual Studio** — основная IDE
- **MSBuild** — сборка из CLI

### Отладка

- **Visual Studio Debugger** — пошаговая отладка
- **x64dbg** — низкоуровневая отладка
- **IDA Free** — дизассемблирование

### Анализ

- **Process Hacker** — мониторинг процессов
- **API Monitor** — перехват API вызовов
- **Zydis/Capstone** — дизассемблеры

---

## 📧 Поддержка

### Проблемы с документацией?

1. Проверь [QUICKSTART.md](../QUICKSTART.md)
2. Посмотри [BUILD.md](../BUILD.md)
3. Создай Issue на GitHub

### Вопросы по коду?

1. Изучи [docs/Architecture.md](Architecture.md)
2. Прочитай [docs/x64_Hooking_Guide.md](x64_Hooking_Guide.md)
3. Спроси в GitHub Discussions

### Нашёл ошибку?

1. Создай Issue с тегом `documentation`
2. Опиши проблему
3. Предложи исправление (опционально)

---

## 📈 Статистика документации

| Тип | Количество |
|-----|------------|
| Основных документов | 5 |
| Технических документов | 4 |
| Примеров кода | 20+ |
| Диаграмм | 10+ |
| Строк документации | 2000+ |

---

## 🎯 Навигация

### Я новичок, с чего начать?

1. 👉 [QUICKSTART.md](../QUICKSTART.md)
2. 👉 [README.md](../README.md)
3. 👉 [docs/Project_Overview.md](Project_Overview.md)

### Я разработчик, хочу внести вклад

1. 👉 [CONTRIBUTING.md](../CONTRIBUTING.md)
2. 👉 [docs/Architecture.md](Architecture.md)
3. 👉 [docs/Project_Checklist.md](Project_Checklist.md)

### Я изучаю x64 hooking

1. 👉 [docs/x64_Hooking_Guide.md](x64_Hooking_Guide.md)
2. 👉 [HookCore/include/TrampolineHook.h](../HookCore/include/TrampolineHook.h)
3. 👉 [HookCore/src/TrampolineHook.cpp](../HookCore/src/TrampolineHook.cpp)

---

**Вся документация на месте! Приятного изучения!** 📚✨
