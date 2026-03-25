#include "TrampolineHook.h"
#include "MemoryProtection.h"
#include <iostream>
#include <vector>

namespace HookCore {

// ==================== X64 Helper Functions ====================

namespace X64 {

size_t createRelativeJump(uint8_t* buffer, void* from, void* to) {
    // ═══════════════════════════════════════════════════════════
    // JMP rel32 (E9) - 5 байт
    // ═══════════════════════════════════════════════════════════
    // Вычисляем относительное смещение
    // Смещение считается от адреса следующей инструкции (from + 5)
    //
    // ⚠️ ОГРАНИЧЕНИЕ: ±2GB от текущей позиции
    // Если hook слишком далеко - используем createAbsoluteJump

    int64_t delta = reinterpret_cast<int64_t>(to) - (reinterpret_cast<int64_t>(from) + 5);

    // Проверяем, что смещение помещается в 32 бита
    if (delta < INT32_MIN || delta > INT32_MAX) {
        return 0;  // Слишком далеко для относительного прыжка
    }

    buffer[0] = 0xE9;  // JMP rel32
    *reinterpret_cast<int32_t*>(&buffer[1]) = static_cast<int32_t>(delta);

    return 5;
}

size_t createAbsoluteJump(uint8_t* buffer, void* target) {
    // ═══════════════════════════════════════════════════════════
    // JMP [RIP + 0] (FF 25 00 00 00 00) + адрес (8 байт)
    // ═══════════════════════════════════════════════════════════
    // Всего 14 байт
    //
    // Формат:
    //   FF 25 00 00 00 00  <address64>
    //
    // 👉 Использует RIP-relative addressing
    // 👉 Работает на любых расстояниях
    // 👉 Рекомендуется для x64

    buffer[0] = 0xFF;  // JMP
    buffer[1] = 0x25;  // [RIP + disp32]
    *reinterpret_cast<int32_t*>(&buffer[2]) = 0;  // disp32 = 0
    *reinterpret_cast<uintptr_t*>(&buffer[6]) = reinterpret_cast<uintptr_t>(target);

    return 14;
}

size_t createMovJump(uint8_t* buffer, void* target) {
    // ═══════════════════════════════════════════════════════════
    // mov rax, <address> + jmp rax
    // ═══════════════════════════════════════════════════════════
    // Всего 12 байт
    //
    // Формат:
    //   48 B8 <address64>  mov rax, <address>
    //   FF E0              jmp rax
    //
    // 👉 Самый компактный абсолютный переход
    // 👉 Работает на любых расстояниях
    // 👉 Использует RAX (безопасно, т.к. это volatile регистр)

    buffer[0] = 0x48;  // REX.W
    buffer[1] = 0xB8;  // MOV r64, imm64
    *reinterpret_cast<uintptr_t*>(&buffer[2]) = reinterpret_cast<uintptr_t>(target);
    buffer[10] = 0xFF;  // JMP r64
    buffer[11] = 0xE0;  // JMP RAX

    return 12;
}

size_t createPushRet(uint8_t* buffer, void* target) {
    // ═══════════════════════════════════════════════════════════
    // PUSH imm32 + RET
    // ═══════════════════════════════════════════════════════════
    // Всего 6 байт
    //
    // Формат:
    //   68 <imm32>  PUSH imm32
    //   C3          RET
    //
    // ⚠️ РАБОТАЕТ ТОЛЬКО для адресов в нижних 4GB
    // ⚠️ Не рекомендуется для общего кода

    uintptr_t addr = reinterpret_cast<uintptr_t>(target);
    
    if (addr > 0xFFFFFFFFULL) {
        // Адрес слишком большой для 32-битного imm
        return 0;
    }

    buffer[0] = 0x68;  // PUSH imm32
    *reinterpret_cast<uint32_t*>(&buffer[1]) = static_cast<uint32_t>(addr);
    buffer[5] = 0xC3;  // RET

    return 6;
}

// ==================== Анализ инструкций ====================

bool isRipRelative(const uint8_t* instruction) {
    // ═══════════════════════════════════════════════════════════
    // Проверка: является ли инструкция RIP-relative
    // ═══════════════════════════════════════════════════════════
    // RIP-relative инструкции имеют формат:
    //   <opcode> [rip + disp32]
    //
    // Опкоды с RIP-relative:
    //   8B / 89 - MOV
    //   03 / 01 - ADD
    //   2B / 29 - SUB
    //   33 / 31 - XOR
    //   и другие...
    //
    // ModR/M байт:
    //   mod = 00, r/m = 101 → [RIP + disp32]

    if (!instruction) return false;

    // Пропускаем префиксы (REX, etc.)
    size_t offset = 0;
    while ((instruction[offset] & 0xF0) == 0x40) {  // REX префиксы
        offset++;
    }

    if (instruction[offset] == 0x0F) {  // Two-byte opcode
        offset++;
    }

    // Основной opcode
    uint8_t opcode = instruction[offset];
    offset++;

    // ModR/M байт
    uint8_t modrm = instruction[offset];

    // Проверяем mod (биты 7-6) и r/m (биты 2-0)
    uint8_t mod = (modrm >> 6) & 0x03;
    uint8_t rm = modrm & 0x07;

    // mod = 00, rm = 101 → [RIP + disp32]
    return (mod == 0x00 && rm == 0x05);
}

bool fixRipRelative(uint8_t* instruction, int64_t offset) {
    // ═══════════════════════════════════════════════════════════
    // Скорректировать RIP-relative адрес для новой позиции
    // ═══════════════════════════════════════════════════════════
    // Если инструкция была: [rip + old_disp]
    // Новая инструкция должна быть: [rip + new_disp]
    //
    // new_disp = old_disp + (old_rip - new_rip)

    if (!instruction || !isRipRelative(instruction)) {
        return false;
    }

    // Находим disp32 (обычно после ModR/M)
    size_t dispOffset = 2;
    
    // Пропускаем REX префиксы
    size_t i = 0;
    while ((instruction[i] & 0xF0) == 0x40) {
        i++;
        dispOffset++;
    }
    
    if (instruction[i] == 0x0F) {  // Two-byte opcode
        dispOffset++;
    }
    
    dispOffset += 2;  // opcode + ModR/M

    // Читаем старое смещение
    int32_t oldDisp = *reinterpret_cast<int32_t*>(instruction + dispOffset);

    // Вычисляем новое смещение
    int64_t newDisp64 = static_cast<int64_t>(oldDisp) + offset;

    // Проверяем, что помещается в 32 бита
    if (newDisp64 < INT32_MIN || newDisp64 > INT32_MAX) {
        return false;  // Не помещается
    }

    *reinterpret_cast<int32_t*>(instruction + dispOffset) = static_cast<int32_t>(newDisp64);

    return true;
}

size_t findInstructionBoundary(const uint8_t* code, size_t minLength) {
    // ═══════════════════════════════════════════════════════════
    // Найти конец инструкции (для safe hooking)
    // ═══════════════════════════════════════════════════════════
    // Мы НЕ можем перехватить посередине инструкции!
    //
    // Алгоритм:
    //   1. Начинаем с minLength
    //   2. Проверяем, является ли это границей инструкции
    //   3. Если нет - ищем дальше

    if (!code || minLength == 0) {
        return 0;
    }

    // Простая эвристика: ищем до minLength + 15
    // В реальности нужен полноценный дизассемблер (Zydis, Capstone)
    
    size_t maxSearch = minLength + 15;
    
    for (size_t i = minLength; i < maxSearch; i++) {
        // Проверяем, не является ли текущая позиция серединой инструкции
        // Эвристика: если байт выглядит как начало инструкции - ок
        
        uint8_t byte = code[i];
        
        // Некоторые опкоды не могут быть в середине
        if (byte == 0x90) {  // NOP
            return i;
        }
        
        // RET, INT3
        if (byte == 0xC3 || byte == 0xCC) {
            return i;
        }
    }

    // Возвращаем minLength + 15 как безопасный вариант
    return minLength + 15;
}

} // namespace X64

// ==================== TrampolineHook ====================

TrampolineHook::TrampolineHook(const HookConfig& config)
    : target_(config.targetFunction)
    , hookFunction_(config.hookFunction)
    , hookLength_(config.hookLength) {
}

TrampolineHook::~TrampolineHook() {
    if (status_ == HookStatus::Enabled || status_ == HookStatus::Installed) {
        disable();
    }
    
    // Освобождаем gateway
    if (gateway_) {
        VirtualFree(gateway_, 0, MEM_RELEASE);
        gateway_ = nullptr;
    }
}

bool TrampolineHook::setTarget(void* target) {
    if (status_ != HookStatus::NotInstalled && status_ != HookStatus::Error) {
        return false;  // Уже установлен
    }
    target_ = target;
    return true;
}

bool TrampolineHook::setHookFunction(void* hookFunc) {
    if (status_ != HookStatus::NotInstalled && status_ != HookStatus::Error) {
        return false;
    }
    hookFunction_ = hookFunc;
    return true;
}

bool TrampolineHook::setHookLength(size_t length) {
    if (length < 5) {
        errorMessage_ = "Длина хука должна быть >= 5 байт";
        return false;
    }
    hookLength_ = length;
    return true;
}

HookResult TrampolineHook::install() {
    HookResult result;
    
    if (!target_ || !hookFunction_) {
        result.status = HookStatus::Error;
        result.errorMessage = "Целевая функция или функция хука не установлены";
        return result;
    }
    
    if (status_ == HookStatus::Enabled || status_ == HookStatus::Installed) {
        result.status = HookStatus::Error;
        result.errorMessage = "Хук уже установлен";
        return result;
    }
    
    // Сохраняем оригинальные байты
    uint8_t* targetBytes = reinterpret_cast<uint8_t*>(target_);
    originalBytesSize_ = hookLength_;
    
    if (originalBytesSize_ > originalBytes_.size()) {
        originalBytesSize_ = originalBytes_.size();
    }
    
    memcpy(originalBytes_.data(), targetBytes, originalBytesSize_);
    
    // Создаём gateway (трамплин)
    if (!createGateway()) {
        result.status = HookStatus::Error;
        result.errorMessage = "Не удалось создать gateway";
        return result;
    }
    
    // Записываем хук
    if (!writeHook()) {
        result.status = HookStatus::Error;
        result.errorMessage = "Не удалось записать хук";
        return result;
    }
    
    status_ = HookStatus::Installed;
    result.status = HookStatus::Installed;
    
    std::cout << "[TrampolineHook] Хук установлен: " << target_ << " -> " << hookFunction_ << std::endl;
    
    return result;
}

bool TrampolineHook::enable() {
    if (status_ == HookStatus::Enabled) {
        return true;  // Уже включён
    }
    
    if (status_ != HookStatus::Installed && status_ != HookStatus::Disabled) {
        return false;  // Не установлен или ошибка
    }
    
    // Записываем хук
    if (!writeHook()) {
        status_ = HookStatus::Error;
        return false;
    }
    
    status_ = HookStatus::Enabled;
    std::cout << "[TrampolineHook] Хук включён" << std::endl;
    
    return true;
}

bool TrampolineHook::disable() {
    if (status_ == HookStatus::Disabled || status_ == HookStatus::NotInstalled) {
        return true;  // Уже выключен
    }
    
    if (status_ != HookStatus::Enabled && status_ != HookStatus::Installed) {
        return false;
    }
    
    // Восстанавливаем оригинальные байты
    if (!restoreOriginal()) {
        status_ = HookStatus::Error;
        return false;
    }
    
    status_ = HookStatus::Disabled;
    std::cout << "[TrampolineHook] Хук выключен" << std::endl;
    
    return true;
}

bool TrampolineHook::createGateway() {
    // Выделяем память для gateway
    // Gateway содержит:
    // 1. Оригинальные байты
    // 2. JMP обратно в целевую функцию (после хука)
    
    size_t gatewaySize = originalBytesSize_ + 14;  // +14 для абсолютного JMP
    
    gateway_ = VirtualAlloc(nullptr, gatewaySize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    
    if (!gateway_) {
        std::cerr << "[TrampolineHook] Ошибка выделения памяти для gateway" << std::endl;
        return false;
    }
    
    // Копируем оригинальные байты в gateway
    memcpy(gateway_, originalBytes_.data(), originalBytesSize_);
    
    // Добавляем JMP обратно в целевую функцию (после перехваченных байтов)
    uint8_t* gatewayEnd = reinterpret_cast<uint8_t*>(gateway_) + originalBytesSize_;
    void* targetAfterHook = reinterpret_cast<uint8_t*>(target_) + originalBytesSize_;
    
    X64::createAbsoluteJump(gatewayEnd, targetAfterHook);
    
    std::cout << "[TrampolineHook] Gateway создан: " << gateway_ << std::endl;
    
    return true;
}

bool TrampolineHook::writeHook() {
    // Записываем JMP в целевую функцию
    std::vector<uint8_t> hookBytes(hookLength_, 0x90);  // Заполняем NOP
    
    // Используем абсолютный прыжок (надёжнее для x64)
    size_t jumpSize = X64::createAbsoluteJump(hookBytes.data(), hookFunction_);
    
    if (jumpSize == 0) {
        std::cerr << "[TrampolineHook] Ошибка создания прыжка" << std::endl;
        return false;
    }
    
    // Записываем хук в память
    ScopedMemoryWrite writer(target_, hookLength_);
    
    if (!writer.isValid()) {
        std::cerr << "[TrampolineHook] Ошибка изменения защиты памяти" << std::endl;
        return false;
    }
    
    // Записываем JMP инструкцию
    if (!writer.writeBytes(hookBytes.data(), jumpSize)) {
        std::cerr << "[TrampolineHook] Ошибка записи хука" << std::endl;
        return false;
    }
    
    // Заполняем оставшиеся байты NOP (если нужно)
    if (hookLength_ > jumpSize) {
        std::vector<uint8_t> nops(hookLength_ - jumpSize, 0x90);
        writer.writeBytes(nops.data(), nops.size(), jumpSize);
    }
    
    return true;
}

bool TrampolineHook::restoreOriginal() {
    if (!target_ || originalBytesSize_ == 0) {
        return false;
    }
    
    ScopedMemoryWrite writer(target_, originalBytesSize_);
    
    if (!writer.isValid()) {
        std::cerr << "[TrampolineHook] Ошибка изменения защиты памяти" << std::endl;
        return false;
    }
    
    // Восстанавливаем оригинальные байты
    if (!writer.writeBytes(originalBytes_.data(), originalBytesSize_)) {
        std::cerr << "[TrampolineHook] Ошибка восстановления оригинальных байтов" << std::endl;
        return false;
    }
    
    return true;
}

} // namespace HookCore
