# 🏗 Архитектура Advanced Hook Framework

**Детальное описание компонентов и взаимодействий**

---

## 📐 1. Общая схема

```
┌─────────────────────────────────────────────────────────────────┐
│                        Target Process                            │
│  ┌───────────────────────────────────────────────────────────┐  │
│  │                    EngineSim.exe                           │  │
│  │                                                            │  │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐    │  │
│  │  │   Entity     │  │   Engine     │  │  Components  │    │  │
│  │  │   System     │  │   Game Loop  │  │  (Transform, │    │  │
│  │  │              │  │              │  │   Health,    │    │  │
│  │  │              │  │              │  │   Movement)  │    │  │
│  │  └──────────────┘  └──────────────┘  └──────────────┘    │  │
│  │                                                            │  │
│  │  ┌────────────────────────────────────────────────────┐   │  │
│  │  │           Hooked Functions (не экспортируются)     │   │  │
│  │  │  • UpdateEntities()  • ApplyDamage()  • RenderFrame│   │  │
│  │  └────────────────────────────────────────────────────┘   │  │
│  └───────────────────────────────────────────────────────────┘  │
│                              ▲                                   │
│                              │ Inject (CreateRemoteThread)       │
│                              │                                   │
│  ┌───────────────────────────┴───────────────────────────────┐  │
│  │                    CheatModule.dll                         │  │
│  │                                                            │  │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐    │  │
│  │  │   God Mode   │  │  Speed Hack  │  │   Render     │    │  │
│  │  │              │  │              │  │   Overlay    │    │  │
│  │  └──────────────┘  └──────────────┘  └──────────────┘    │  │
│  │                                                            │  │
│  │  ┌────────────────────────────────────────────────────┐   │  │
│  │  │              Input Handler (F1-F4)                 │   │  │
│  │  └────────────────────────────────────────────────────┘   │  │
│  └───────────────────────────────────────────────────────────┘  │
│                              ▲                                   │
│                              │ Загружает                         │
│                              │                                   │
│  ┌───────────────────────────┴───────────────────────────────┐  │
│  │                     HookCore.dll                           │  │
│  │                                                            │  │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐    │  │
│  │  │   Pattern    │  │  Trampoline  │  │    Hook      │    │  │
│  │  │   Scanner    │  │     Hook     │  │   Manager    │    │  │
│  │  └──────────────┘  └──────────────┘  └──────────────┘    │  │
│  │                                                            │  │
│  │  ┌──────────────┐  ┌──────────────┐                       │  │
│  │  │   Memory     │  │   MinHook    │                       │  │
│  │  │  Protection  │  │  Comparison  │                       │  │
│  │  └──────────────┘  └──────────────┘                       │  │
│  └───────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
                              ▲
                              │
                    ┌─────────┴─────────┐
                    │   Injector.exe    │
                    │                   │
                    │  • OpenProcess    │
                    │  • VirtualAllocEx │
                    │  • LoadLibrary    │
                    └───────────────────┘
```

---

## 🧩 2. Компоненты HookCore

### Pattern Scanner

```
┌────────────────────────────────────────────┐
│           PatternScanner                   │
│                                            │
│  parsePattern("48 8B ?? ?? ?? 89")         │
│       │                                    │
│       ▼                                    │
│  ┌───────────────────────────────────┐    │
│  │  Pattern: [(0x48, 0xFF),          │    │
│  │           (0x8B, 0xFF),          │    │
│  │           (0x00, 0x00), ...]      │    │
│  └───────────────────────────────────┘    │
│       │                                    │
│       ▼                                    │
│  scanRange(moduleBase, moduleSize)         │
│       │                                    │
│       ▼                                    │
│  matchBytes(data, pattern)                 │
│       │                                    │
│       ▼                                    │
│  Found: 0x12345678                         │
└────────────────────────────────────────────┘
```

---

### Trampoline Hook

```
Оригинальная функция (Target):
┌─────────────────────────────────────────┐
│  48 89 5C 24 10    mov [rsp+10], rbx    │
│  48 89 74 24 18    mov [rsp+18], rsi    │
│  57                push rdi             │
│  48 83 EC 20       sub rsp, 20          │
│         ...                               │
└─────────────────────────────────────────┘
         │
         │ JMP (перехват)
         ▼
┌─────────────────────────────────────────┐
│           Hook Function                 │
│                                         │
│  ; сохраняем регистры                   │
│  push rax                               │
│  push rcx                               │
│                                         │
│  ; вызываем наш код                     │
│  call CheatLogic                        │
│                                         │
│  ; вызываем gateway (оригинал)          │
│  mov rax, gateway_address               │
│  jmp rax                                │
└─────────────────────────────────────────┘
         │
         │ Gateway (трамплин)
         ▼
┌─────────────────────────────────────────┐
│              Gateway                    │
│                                         │
│  48 89 5C 24 10    mov [rsp+10], rbx    │
│  48 89 74 24 18    mov [rsp+18], rsi    │
│  57                push rdi             │
│  48 83 EC 20       sub rsp, 20          │
│  FF 25 00 00 00 00 jmp [rip+0]          │
│  <target+14>       ; возврат в оригинал │
└─────────────────────────────────────────┘
         │
         │ Возврат
         ▼
Оригинальная функция (продолжение):
┌─────────────────────────────────────────┐
│  48 8B 05 ...        mov rax, [rip+...] │
│         ...                               │
└─────────────────────────────────────────┘
```

---

### Hook Manager

```
┌─────────────────────────────────────────────┐
│              HookManager                    │
│                                             │
│  hooks_: unordered_map<string, HookInfo>    │
│                                             │
│  ┌─────────────────────────────────────┐   │
│  │  addTrampolineHook(name, target,    │   │
│  │                    hookFunc)        │   │
│  │       │                              │   │
│  │       ▼                              │   │
│  │  создать TrampolineHook             │   │
│  │  установить в память                │   │
│  │  сохранить в map                    │   │
│  └─────────────────────────────────────┘   │
│                                             │
│  ┌─────────────────────────────────────┐   │
│  │  enableHook(name)                   │   │
│  │       │                              │   │
│  │       ▼                              │   │
│  │  записать JMP в target              │   │
│  │  status = Enabled                   │   │
│  └─────────────────────────────────────┘   │
│                                             │
│  ┌─────────────────────────────────────┐   │
│  │  disableHook(name)                  │   │
│  │       │                              │   │
│  │       ▼                              │   │
│  │  восстановить оригинальные байты    │   │
│  │  status = Disabled                  │   │
│  └─────────────────────────────────────┘   │
│                                             │
│  ┌─────────────────────────────────────┐   │
│  │  removeHook(name)                   │   │
│  │       │                              │   │
│  │       ▼                              │   │
│  │  disableHook()                      │   │
│  │  освободить gateway                 │   │
│  │  удалить из map                     │   │
│  └─────────────────────────────────────┘   │
└─────────────────────────────────────────────┘
```

---

## 🔄 3. Жизненный цикл хука

```
┌──────────────┐
│  NotInstalled │
└──────┬───────┘
       │
       │ setTarget(), setHookFunction()
       │
       ▼
┌──────────────┐
│  Configured   │
└──────┬───────┘
       │
       │ install()
       │  ├─ сохранить оригинальные байты
       │  ├─ создать gateway
       │  └─ записать JMP
       │
       ▼
┌──────────────┐
│  Installed    │◄──────┐
└──────┬───────┘       │
       │               │ enable()
       │ enable()      │
       ▼               │
┌──────────────┐       │
│   Enabled    │───────┘
└──────┬───────┘
       │
       │ disable()
       │  └─ восстановить оригинал
       │
       ▼
┌──────────────┐
│   Disabled   │
└──────┬───────┘
       │
       │ remove()
       │  ├─ disable()
       │  └─ освободить gateway
       │
       ▼
┌──────────────┐
│   Removed    │
└──────────────┘
```

---

## 🧠 4. Cheat Module архитектура

```
┌──────────────────────────────────────────────┐
│            CheatModule                       │
│                                              │
│  ┌────────────────────────────────────────┐ │
│  │            God Mode                    │ │
│  │                                        │ │
│  │  initialize():                         │ │
│  │    └─ найти ApplyDamage через scanner  │ │
│  │                                        │ │
│  │  enable():                             │ │
│  │    └─ установить хук                   │ │
│  │                                        │ │
│  │  ApplyDamage_Hook(entity, amount):     │ │
│  │    if (enabled) return false;          │ │
│  │    return original(entity, amount);    │ │
│  └────────────────────────────────────────┘ │
│                                              │
│  ┌────────────────────────────────────────┐ │
│  │           Speed Hack                   │ │
│  │                                        │ │
│  │  multiplier = 2.0f                     │ │
│  │                                        │ │
│  │  MovementUpdate_Hook(component, dt):   │ │
│  │    if (enabled)                        │ │
│  │      dt *= multiplier;                 │ │
│  │    return original(component, dt);     │ │
│  └────────────────────────────────────────┘ │
│                                              │
│  ┌────────────────────────────────────────┐ │
│  │         Render Overlay                 │ │
│  │                                        │ │
│  │  lines: vector<string>                 │ │
│  │                                        │ │
│  │  RenderFrame_Hook():                   │ │
│  │    original();                         │ │
│  │    if (enabled)                        │ │
│  │      drawText(lines);                  │ │
│  └────────────────────────────────────────┘ │
│                                              │
│  ┌────────────────────────────────────────┐ │
│  │          Input Handler                 │ │
│  │                                        │ │
│  │  hotkeys: map<BYTE, Callback>          │ │
│  │                                        │ │
│  │  processInput():                       │ │
│  │    for key in 0..255:                  │ │
│  │      if (pressed && !wasPressed)       │ │
│  │        hotkeys[key]();                 │ │
│  └────────────────────────────────────────┘ │
└──────────────────────────────────────────────┘
```

---

## 🔐 5. Безопасность и стабильность

### Memory Protection

```
┌────────────────────────────────────────┐
│      ScopedMemoryWrite                 │
│                                        │
│  Constructor:                          │
│    └─ VirtualProtect(                  │
│        PAGE_EXECUTE_READWRITE          │
│      )                                 │
│                                        │
│  writeBytes(data, size):               │
│    └─ memcpy + FlushInstructionCache   │
│                                        │
│  Destructor:                           │
│    └─ VirtualProtect(                  │
│        oldProtection                   │
│      )  ← RAII                         │
└────────────────────────────────────────┘
```

### Thread Safety

```
HookManager использует:
  • unordered_map с мьютексом (в production)
  • атомарные операции для статусов
  • safe point для включения/выключения
```

---

## 📊 6. Производительность

### Overhead хука

```
Без хука:  [функция] → 100ns

С хуком:   [JMP] → [hook] → [gateway] → [функция]
           └─────────────────────────────→ 150ns (+50%)

Оптимизация:
  • использовать mov+jmp (12 байт) вместо FF 25 (14 байт)
  • минимизировать код в хуке
  • кэшировать результаты
```

### Benchmark

```cpp
// Измерение overhead
auto start = chrono::high_resolution_clock::now();
for (int i = 0; i < 1000000; i++) {
    hookedFunction();
}
auto end = chrono::high_resolution_clock::now();
auto duration = end - start;
```

---

## 🎯 7. Расширение

### Добавление нового чита

```cpp
// 1. Создать заголовок
class NewCheat {
public:
    static NewCheat& getInstance();
    bool initialize();
    void enable();
    void disable();
    bool isEnabled() const;
    
    static void __fastcall Target_Hook(void* self);
    
private:
    bool enabled_ = false;
    void* originalFunction_ = nullptr;
};

// 2. Реализовать
NewCheat& NewCheat::getInstance() {
    static NewCheat instance;
    return instance;
}

bool NewCheat::initialize() {
    auto& scanner = PatternScanner::getInstance();
    auto result = scanner.findPattern(L"EngineSim.exe", "48 8B ...");
    
    if (result.valid()) {
        originalFunction_ = result.address;
        HookManager::getInstance().addTrampolineHook(
            "NewCheat",
            originalFunction_,
            Target_Hook
        );
        return true;
    }
    return false;
}

// 3. Зарегистрировать горячую клавишу
InputHandler::getInstance().registerHotkey(0x75, [] {  // F6
    NewCheat::getInstance().toggle();
});
```

---

**Эта архитектура масштабируема и готова к production!** 🚀
