#pragma once

#include <windows.h>
#include <cstdint>
#include <memory>
#include <array>
#include <string>

namespace HookCore {

// Конфигурация хука
struct HookConfig {
    void* targetFunction = nullptr;     // Целевая функция
    void* hookFunction = nullptr;       // Функция хука
    size_t hookLength = 14;             // Длина хука (минимум 5 для JMP, лучше 14 для абсолютного)
    bool useRelativeJump = true;        // Использовать относительный JMP (E9) или абсолютный (FF 25)
};

// Статус хука
enum class HookStatus {
    NotInstalled,
    Installed,
    Enabled,
    Disabled,
    Error
};

// Результат установки хука
struct HookResult {
    HookStatus status = HookStatus::Error;
    std::string errorMessage;  // Сообщение об ошибке

    bool isSuccess() const { 
        return status == HookStatus::Installed || status == HookStatus::Enabled; 
    }
    
    bool isOk() const { return isSuccess(); }
};

// Trampoline Hook - с сохранением оригинальной функциональности
class TrampolineHook {
public:
    TrampolineHook() = default;
    explicit TrampolineHook(const HookConfig& config);
    ~TrampolineHook();
    
    // Настройка хука
    bool setTarget(void* target);
    bool setHookFunction(void* hookFunc);
    bool setHookLength(size_t length);
    
    // Установка хука
    HookResult install();
    
    // Включение/выключение
    bool enable();
    bool disable();
    
    // Статус
    HookStatus getStatus() const { return status_; }
    
    // Получить оригинальную функцию (gateway)
    // Через неё можно вызвать оригинальную функцию
    void* getGateway() const { return gateway_; }
    
    // Вызов оригинальной функции (если нужно)
    template<typename FuncType>
    auto callOriginal(FuncType func, auto... args) {
        if (!gateway_) return nullptr;
        auto original = reinterpret_cast<FuncType>(gateway_);
        return original(args...);
    }

private:
    // Создание gateway (трамплина)
    bool createGateway();
    
    // Запись хука
    bool writeHook();
    
    // Восстановление оригинальных байтов
    bool restoreOriginal();
    
    void* target_ = nullptr;
    void* hookFunction_ = nullptr;
    void* gateway_ = nullptr;
    
    size_t hookLength_ = 14;
    
    // Сохранённые оригинальные байты
    std::array<uint8_t, 16> originalBytes_{};
    size_t originalBytesSize_ = 0;
    
    HookStatus status_ = HookStatus::NotInstalled;
    std::string errorMessage_;
};

// Вспомогательные функции для x64
namespace X64 {

// === x64 Calling Convention (Microsoft) ===
// RCX, RDX, R8, R9 - первые 4 аргумента
// RSP - выравнивание по 16 байт перед call
// RAX - возвращаемое значение

// Создать инструкцию JMP (relative)
// E9 + относительное смещение (4 байта)
// ⚠️ Ограничение: ±2GB от текущей позиции
// Возвращает: 5 байт при успехе, 0 при ошибке (слишком далеко)
size_t createRelativeJump(uint8_t* buffer, void* from, void* to);

// Создать абсолютный JMP через memory operand
// FF 25 00 00 00 00 + адрес (8 байт)
// 👉 Использует RIP-relative addressing
// 👉 14 байт total, работает на любых расстояниях
size_t createAbsoluteJump(uint8_t* buffer, void* target);

// Создать последовательность mov + jmp
// 48 B8 <addr64> + FF E0
// 👉 mov rax, <address> + jmp rax
// 👉 12 байт, самый компактный абсолютный переход
size_t createMovJump(uint8_t* buffer, void* target);

// Создать push + ret (для простых хуков)
// 68 <imm32> + C3
// ⚠️ Работает только для адресов в нижних 4GB
size_t createPushRet(uint8_t* buffer, void* target);

// === Анализ инструкций ===

// Проверить, является ли инструкция RIP-relative
bool isRipRelative(const uint8_t* instruction);

// Скорректировать RIP-relative адрес для новой позиции
bool fixRipRelative(uint8_t* instruction, int64_t offset);

// Найти конец инструкции (для safe hooking)
size_t findInstructionBoundary(const uint8_t* code, size_t minLength);

} // namespace X64

} // namespace HookCore
