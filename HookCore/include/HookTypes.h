#pragma once

#include <cstdint>
#include <string>

namespace HookCore {

// Общие типы для системы хуков

// Тип функции для хука
using HookFunction = void(*)();

// Тип оригинальной функции
template<typename Ret, typename... Args>
using FunctionType = Ret(*)(Args...);

// Обёртка для безопасного вызова
template<typename Ret, typename... Args>
class SafeFunctionCall {
public:
    explicit SafeFunctionCall(void* address) : address_(address) {}
    
    Ret call(Args... args) {
        if (!address_) {
            // Возвращаем значение по умолчанию для типа Ret
            return Ret{};
        }
        auto func = reinterpret_cast<FunctionType<Ret, Args...>>(address_);
        return func(args...);
    }
    
    operator bool() const { return address_ != nullptr; }
    void* getAddress() const { return address_; }
    
private:
    void* address_ = nullptr;
};

// Макросы для удобства (использовать осторожно)
#define HOOK_FUNCTION(ret, name, ...) \
    using name##Type = ret(*)(__VA_ARGS__); \
    name##Type name##Original = nullptr;

#define CALL_ORIGINAL(name, ...) \
    (name##Original ? name##Original(__VA_ARGS__) : decltype(name##Original){}())

// Структура для хранения состояния хука
struct HookState {
    bool installed = false;
    bool enabled = false;
    uint64_t installTime = 0;
    uint64_t enableTime = 0;
    std::string lastError;
    
    void markInstalled() {
        installed = true;
        enabled = true;
        installTime = GetTickCount64();
        enableTime = installTime;
    }
    
    void markEnabled() {
        enabled = true;
        enableTime = GetTickCount64();
    }
    
    void markDisabled() {
        enabled = false;
    }
};

} // namespace HookCore
