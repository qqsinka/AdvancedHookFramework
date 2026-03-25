# 🧪 Инструкция по тестированию

## ✅ Статус сборки

**Все модули собраны успешно!**

- ✅ EngineSim.exe - собран и работает
- ✅ HookCore.dll - собрано
- ✅ CheatModule.dll - собрано
- ✅ Injector.exe - собран

---

## 🚀 Быстрый тест

### 1. Запуск EngineSim

```bash
cd D:\TESTHOOK2\build_output
.\EngineSim.exe
```

**Ожидаемый результат:**
- Запускается консольное окно
- Выводится информация о движке
- Запускается игровой цикл (RENDER FRAME)
- Отображаются 3 сущности с HP: 100

### 2. Инжект CheatModule

В **другом терминале**:

```bash
cd D:\TESTHOOK2\build_output
.\Injector.exe EngineSim.exe CheatModule.dll
```

**Ожидаемый результат:**
- Injector находит процесс EngineSim
- DLL загружается в процесс
- В консоли EngineSim появляется:
  ```
  ╔════════════════════════════════════════╗
  ║           CheatModule DLL загружена!   ║
  ╚════════════════════════════════════════╝
  ```

### 3. Проверка читов

После инжекта работают горячие клавиши:

- **F1** - God Mode (бессмертие)
- **F2** - Speed Hack (ускорение)
- **F3** - Render Overlay (статус)
- **F4** - Включить/выключить всё

---

## 📁 Выходные файлы

Все файлы находятся в `D:\TESTHOOK2\build_output\`:

```
build_output/
├── EngineSim.exe         (29 KB)
├── HookCore.dll          (39 KB)
├── CheatModule.dll       (26 KB)
└── Injector.exe          (45 KB)
```

---

## 🐛 Troubleshooting

### "Процесс не найден"

Убедитесь что EngineSim запущен:
```bash
tasklist | findstr EngineSim
```

### "DLL файл не найден"

Используйте полный путь:
```bash
.\Injector.exe EngineSim.exe D:\TESTHOOK2\build_output\CheatModule.dll
```

### "Ошибка доступа"

Запустите Injector от имени администратора.

---

**Проект готов к использованию!** 🎉
