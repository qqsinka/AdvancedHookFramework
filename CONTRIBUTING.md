# 🤝 Contributing Guide

**Приветствуется любой вклад в проект!**

---

## 📝 Как внести вклад

### 1. Fork и клонирование

```bash
git fork https://github.com/yourusername/AdvancedHookFramework
git clone https://github.com/yourusername/AdvancedHookFramework.git
cd AdvancedHookFramework
```

### 2. Создание ветки

```bash
# Для новых фич
git checkout -b feature/amazing-feature

# Для багфиксов
git checkout -b fix/terrible-bug

# Для рефакторинга
git checkout -b refactor/some-module
```

### 3. Внесение изменений

Следуйте правилам:

- **Кодстайль:** Google C++ Style
- **Коммиты:** Conventional Commits
- **Тесты:** Обязательно для новых фич

### 4. Проверка

```bash
# Сборка
cmake --build build --config Release

# Тесты
ctest --test-dir build

# Статический анализ (если есть)
cppcheck --enable=all .
```

### 5. Pull Request

1. Запушьте изменения
2. Создайте PR на GitHub
3. Опишите изменения
4. Дождитесь code review

---

## 📋 Требования к коду

### Кодстайль

```cpp
// Классы и функции: PascalCase
class TrampolineHook { };
void CreateHook() { }

// Переменные: snake_case
void* target_function = nullptr;
int hook_count = 0;

// Константы: UPPER_SNAKE_CASE
constexpr int MAX_HOOKS = 100;

// Приватные члены: suffix _
bool enabled_ = false;
void* address_ = nullptr;
```

### Комментарии

```cpp
// ═══════════════════════════════════════════════════════════
// Заголовок для важных секций
// ═══════════════════════════════════════════════════════════

// Обычные комментарии
// Используются для объяснения логики

///
/// \brief Краткое описание функции
/// \param param Описание параметра
/// \return Возвращаемое значение
///
```

### Обработка ошибок

```cpp
// Плохо:
if (!pointer) {
    // Игнор
}

// Хорошо:
if (!pointer) {
    lastError_ = "Null pointer provided";
    return false;
}

// Отлично:
if (!pointer) {
    lastError_ = "Null pointer provided";
    std::cerr << "[HookCore] " << lastError_ << std::endl;
    return false;
}
```

---

## 🧪 Требования к тестам

### Unit тесты

```cpp
TEST(TrampolineHook, CreateHook) {
    // Arrange
    TrampolineHook hook;
    hook.setTarget((void*)0x12345678);
    hook.setHookFunction((void*)0x87654321);
    
    // Act
    auto result = hook.install();
    
    // Assert
    ASSERT_TRUE(result.isSuccess());
    ASSERT_EQ(hook.getStatus(), HookStatus::Installed);
}
```

### Integration тесты

```cpp
TEST(Integration, FullHookCycle) {
    // 1. Найти функцию через scanner
    auto& scanner = PatternScanner::getInstance();
    auto result = scanner.findPattern(...);
    ASSERT_TRUE(result.valid());
    
    // 2. Установить хук
    auto& manager = HookManager::getInstance();
    bool added = manager.addTrampolineHook("Test", ...);
    ASSERT_TRUE(added);
    
    // 3. Включить/выключить
    manager.toggleHook("Test");
    manager.toggleHook("Test");
    
    // 4. Удалить
    manager.removeHook("Test");
    ASSERT_EQ(manager.getHookCount(), 0);
}
```

---

## 📝 Conventional Commits

### Формат

```
<type>(<scope>): <description>

[optional body]

[optional footer]
```

### Типы

- `feat:` Новая фича
- `fix:` Багфикс
- `docs:` Изменения в документации
- `style:` Форматирование, отступы
- `refactor:` Рефакторинг без изменений функциональности
- `test:` Добавление тестов
- `chore:` Обновление сборки, зависимости

### Примеры

```bash
feat(hook): добавить поддержку RIP-relative инструкций

fix(scanner): исправить поиск паттернов с wildcard

docs(readme): обновить секцию быстрого старта

refactor(memory): упростить ScopedMemoryWrite API

test(core): добавить unit тесты для TrampolineHook

chore(deps): обновить CMake до 3.20
```

---

## 🔍 Code Review

### Чеклист перед отправкой

- [ ] Код компилируется без warning'ов
- [ ] Тесты проходят
- [ ] Документация обновлена
- [ ] Коммиты подписаны правильно
- [ ] Нет лишних изменений (whitespace и т.д.)

### На что обращаем внимание

- **Безопасность:** Нет уязвимостей
- **Производительность:** Нет лишних аллокаций
- **Читаемость:** Код понятен
- **Тесты:** Покрытие достаточное

---

## 🐛 Reporting Bugs

### Шаблон issue

```markdown
**Описание:**
Краткое описание проблемы

**Воспроизведение:**
1. Шаг 1
2. Шаг 2
3. ...

**Ожидаемое поведение:**
Что должно было произойти

**Фактическое поведение:**
Что произошло на самом деле

**Окружение:**
- OS: Windows 11 x64
- Compiler: MSVC 2022
- Version: v1.0.0

**Логи:**
```
[HookCore] Error: ...
```

**Скриншоты:**
(если применимо)
```

---

## 💡 Предложение фич

### Шаблон issue

```markdown
**Проблема:**
Какую проблему решает фича

**Решение:**
Описание предлагаемой фичи

**Альтернативы:**
Какие есть альтернативные решения

**Дополнительно:**
Примеры кода, референсы, и т.д.
```

---

## 📚 Ресурсы для новичков

### Документы проекта

- [README.md](../README.md) - общая информация
- [BUILD.md](../BUILD.md) - инструкция по сборке
- [docs/](../docs/) - подробная документация

### Внешние ресурсы

- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)
- [Conventional Commits](https://www.conventionalcommits.org/)

---

## 🎯 Приоритетные задачи

Ищите issues с лейблами:

- `good first issue` - для новичков
- `help wanted` - нужна помощь
- `high priority` - важно сделать

---

## 📧 Контакты

- **Issues:** GitHub Issues
- **Discussions:** GitHub Discussions
- **Email:** your.email@example.com

---

**Спасибо за вклад в проект!** 🎉
