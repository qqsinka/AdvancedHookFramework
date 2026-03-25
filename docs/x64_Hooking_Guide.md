# 📘 x64 Hooking Guide

**Продвинутые техники для Windows x64**

---

## 🔬 1. Особенности x64 архитектуры

### Calling Convention (Microsoft)

```
Аргументы:
  RCX, RDX, R8, R9  - первые 4 целочисленных аргумента
  XMM0-XMM3         - первые 4 float/double аргумента

Стек:
  RSP               - выравнивание по 16 байт перед CALL
  [RSP+0x20]        - 5-й аргумент (если есть)

Возврат:
  RAX               - целочисленное значение
  XMM0              - float/double

Volatile (не сохраняются):
  RAX, RCX, RDX, R8, R9, R10, R11
  XMM0-XMM5

Non-volatile (сохраняются):
  RBX, RBP, RDI, RSI, R12-R15
  XMM6-XMM15
```

---

## ⚠️ 2. Критические проблемы x64 hooking

### Проблема 1: JMP rel32 ограничен

```asm
E9 <rel32>  ; 5 байт
```

**Проблема:** Смещение ±2GB

```
target_address = 0x00007FF800000000
hook_address     = 0x0000000100000000

delta = 0x7FF700000000  ; ❌ НЕ помещается в int32!
```

**Решение:** Использовать абсолютный JMP

```asm
FF 25 00 00 00 00  <addr64>  ; 14 байт
```

или

```asm
48 B8 <addr64>  ; mov rax, target
FF E0           ; jmp rax      ; 12 байт
```

---

### Проблема 2: RIP-relative addressing

```asm
48 8B 05 12 34 00 00  ; mov rax, [rip+0x3412]
```

**Проблема:** При копировании в trampoline адрес ломается

```
Оригинал: [rip + 0x3412] → 0x12345678
Trampoline: [rip + 0x3412] → 0x87654321  ❌
```

**Решение:** Корректировка смещения

```cpp
new_disp = old_disp + (old_rip - new_rip)
```

---

### Проблема 3: Минимальный размер hook

**Нельзя:** Перехватить 5 байт (как на x86)

**Почему:**
- Инструкции на x64 длиннее
- REX префиксы добавляют байты
- Нужно захватывать полные инструкции

**Решение:** Минимум 12-16 байт

```cpp
// Анализ инструкций
size_t hookSize = 0;
while (hookSize < 14) {
    size_t instrLen = getInstructionLength(code + hookSize);
    hookSize += instrLen;
}
```

---

## 🛠 3. Практические примеры

### Пример 1: Безопасный JMP

```cpp
bool createSafeJump(uint8_t* buffer, void* from, void* to) {
    int64_t delta = (int64_t)to - ((int64_t)from + 5);
    
    if (delta >= INT32_MIN && delta <= INT32_MAX) {
        // Можем использовать rel32
        buffer[0] = 0xE9;
        *(int32_t*)&buffer[1] = (int32_t)delta;
        return 5;
    } else {
        // Нужен абсолютный JMP
        buffer[0] = 0xFF;
        buffer[1] = 0x25;
        *(int32_t*)&buffer[2] = 0;
        *(uint64_t*)&buffer[6] = (uint64_t)to;
        return 14;
    }
}
```

---

### Пример 2: Копирование с RIP-fix

```cpp
bool copyInstructions(void* dest, void* src, size_t length) {
    uint8_t* d = (uint8_t*)dest;
    uint8_t* s = (uint8_t*)src;
    
    int64_t ripOffset = (int64_t)dest - (int64_t)src;
    
    for (size_t i = 0; i < length; ) {
        if (isRipRelative(s + i)) {
            // Копируем + корректируем
            size_t instrLen = getInstructionLength(s + i);
            memcpy(d + i, s + i, instrLen);
            fixRipRelative(d + i, ripOffset);
            i += instrLen;
        } else {
            // Просто копируем
            size_t instrLen = getInstructionLength(s + i);
            memcpy(d + i, s + i, instrLen);
            i += instrLen;
        }
    }
    
    return true;
}
```

---

### Пример 3: Поиск границы инструкции

```cpp
size_t findSafeHookPoint(void* function, size_t minLength) {
    uint8_t* code = (uint8_t*)function;
    
    // Минимум minLength байт
    size_t pos = minLength;
    
    // Ищем безопасную точку
    while (pos < minLength + 15) {
        // Проверяем, не середина ли это инструкции
        if (isInstructionBoundary(code, pos)) {
            return pos;
        }
        pos++;
    }
    
    return pos;  // Возвращаем как есть
}
```

---

## 📊 4. Таблица инструкций для hooking

| Инструкция | Размер | RIP-relative | Notes |
|------------|--------|--------------|-------|
| `JMP rel32` | 5 | ❌ | ±2GB только |
| `JMP [rip]` | 14 | ✅ | Любое расстояние |
| `MOV+JMP` | 12 | ❌ | Любое расстояние |
| `PUSH+RET` | 6 | ❌ | Только <4GB |
| `CALL rel32` | 5 | ❌ | ±2GB только |

---

## 🔍 5. Диагностика проблем

### Краш после hook

**Причина:** Неправильное выравнивание стека

**Решение:**
```asm
; Перед вызовом функции
SUB RSP, 8      ; Выравнивание по 16
CALL function
ADD RSP, 8      ; Восстановление
```

### Неправильные аргументы

**Причина:** RCX/RDX/R8/R9 затёрты

**Решение:** Сохранить в прологе хука
```asm
PUSH RCX
PUSH RDX
PUSH R8
PUSH R9
; ... код хука ...
POP R9
POP R8
POP RDX
POP RCX
```

### Сломанный RIP-relative

**Симптом:** Доступ к неверной памяти

**Диагностика:**
```cpp
if (isRipRelative(instruction)) {
    printf("RIP-relative detected!\n");
    printf("Old disp: %d\n", *(int32_t*)(instruction + dispOffset));
}
```

---

## 🧪 6. Тестирование

### Чеклист перед релизом

- [ ] Hook работает на расстоянии >2GB
- [ ] RIP-relative инструкции корректируются
- [ ] Стек выровнен по 16 байт
- [ ] Все volatile регистры сохранены
- [ ] Gateway возвращает управление правильно
- [ ] Unhook восстанавливает оригинал

### Unit тесты

```cpp
TEST(X64Hook, RelativeJump) {
    uint8_t buffer[16];
    void* from = (void*)0x100000000;
    void* to = (void*)0x100001000;
    
    size_t len = createRelativeJump(buffer, from, to);
    ASSERT_EQ(len, 5);
}

TEST(X64Hook, AbsoluteJump) {
    uint8_t buffer[16];
    void* target = (void*)0x7FF800000000;
    
    size_t len = createAbsoluteJump(buffer, target);
    ASSERT_EQ(len, 14);
}

TEST(X64Hook, RipRelative) {
    uint8_t instr[] = {0x48, 0x8B, 0x05, 0x12, 0x34, 0x00, 0x00};
    ASSERT_TRUE(isRipRelative(instr));
}
```

---

## 📚 7. Дополнительные ресурсы

### Документация

- [Intel SDM](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)
- [AMD Manual](https://www.amd.com/en/developer/amd-manuals.html)
- [Microsoft x64 Calling Convention](https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention)

### Инструменты

- [Zydis Disassembler](https://zydis.re/) - дизассемблер
- [Capstone](https://www.capstone-engine.org/) - фреймворк
- [IDA Free](https://hex-rays.com/ida-free/) - дизассемблер

---

**Это знание отличает новичка от профессионала!** 🔥
