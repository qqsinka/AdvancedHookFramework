# ⚡ Quick Start

**Быстрый старт за 5 минут**

---

## 1️⃣ Сборка (выберите один вариант)

### Visual Studio (рекомендуется)

```bash
# Откройте решение
AdvancedHookFramework.sln

# Выберите Release + x64
# Нажмите Ctrl+Shift+B
```

### CMake

```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

### build.bat

```bash
build.bat
```

---

## 2️⃣ Запуск EngineSim

```bash
cd x64\Release
.\EngineSim.exe
```

**Ожидаемый вывод:**
```
╔════════════════════════════════════════╗
║   EngineSim v1.0 - Mini Game Engine    ║
║   Для тестирования Hook Framework       ║
╚════════════════════════════════════════╝

[Engine] Инициализация движка...
[Engine] Создано сущностей: 3
[Engine] Запуск игрового цикла...

=== RENDER FRAME 1 ===
Entity #1 Pos: (0, 0, 0) HP: 100
Entity #2 Pos: (10, 0, 0) HP: 100
Entity #3 Pos: (-10, 0, 0) HP: 100
```

---

## 3️⃣ Инжект CheatModule

**В другом терминале:**

```bash
cd x64\Release
.\Injector.exe EngineSim.exe CheatModule.dll
```

**Ожидаемый вывод:**
```
╔════════════════════════════════════════╗
║          Advanced Hook Framework       ║
║                    v1.0                ║
╚════════════════════════════════════════╝

Параметры:
  Процесс: EngineSim.exe
  DLL: D:\TESTHOOK2\x64\Release\CheatModule.dll
  Ожидание: нет

Процесс найден, PID: 12345

[Injector] Начало инжекта в процесс 12345
[Injector] Процесс открыт
[Injector] Память выделена
[Injector] DLL загружен

╔════════════════════════════════════════╗
║              ИНЖЕКТ УСПЕШНО ЗАВЕРШЁН!  ║
╚════════════════════════════════════════╝
```

---

## 4️⃣ Использование читов

### Горячие клавиши

| Клавиша | Действие |
|---------|----------|
| **F1** | God Mode (бессмертие) |
| **F2** | Speed Hack (ускорение 2x) |
| **F3** | Render Overlay (статус) |
| **F4** | Включить/выключить всё |

### Пример сессии

```
1. Запустить EngineSim
2. Сделать инжект CheatModule
3. Нажать F1 → God Mode включён
4. Враги атакуют → урон игнорируется
5. Нажать F2 → Speed Hack включён
6. Движение ускорено в 2 раза
7. Нажать F3 → Overlay показывает статус
8. Нажать F4 → Всё выключено
```

---

## 🐛 Troubleshooting

### "Процесс не найден"

**Решение:**
```bash
# Проверьте, что EngineSim запущен
tasklist | findstr EngineSim

# Или используйте --wait
.\Injector.exe --wait EngineSim.exe CheatModule.dll
```

### "DLL файл не найден"

**Решение:**
```bash
# Используйте полный путь
.\Injector.exe EngineSim.exe D:\TESTHOOK2\x64\Release\CheatModule.dll
```

### "Ошибка доступа"

**Решение:**
- Запустите Injector от имени администратора
- Проверьте антивирус (может блокировать инжект)

### "Хук не работает"

**Решение:**
```bash
# Включите логирование в EngineSim
# Проверьте, что функции найдены
[HookCore] Pattern found at: 0x12345678
```

---

## 📚 Следующие шаги

### Изучение кода

1. Начните с [README.md](README.md)
2. Прочитайте [docs/Architecture.md](docs/Architecture.md)
3. Изучите [docs/x64_Hooking_Guide.md](docs/x64_Hooking_Guide.md)

### Модификация

1. Добавьте новый чит в `CheatModule/`
2. Измените паттерн в `HookCore/`
3. Протестируйте изменения

### Публикация

1. Fork на GitHub
2. Внесите изменения
3. Создайте Pull Request

---

## 🎯 Проверка работоспособности

### Чеклист

- [ ] EngineSim запускается и работает
- [ ] Injector находит процесс
- [ ] DLL загружается без ошибок
- [ ] F1 включает God Mode
- [ ] F2 включает Speed Hack
- [ ] F3 показывает Overlay
- [ ] Повторное нажатие выключает
- [ ] Нет крашей и утечек

### Если всё работает

**Поздравляю!** 🎉

Вы успешно собрали и запустили Advanced Hook Framework!

---

## 📧 Помощь

Если что-то не работает:

1. Проверьте [BUILD.md](BUILD.md)
2. Посмотрите [docs/Project_Checklist.md](docs/Project_Checklist.md)
3. Создайте Issue на GitHub

---

**Удачи в изучении hook framework!** 🚀
