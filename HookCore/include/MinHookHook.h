#pragma once

#include <windows.h>
#include <string>

// Вперёд объявляем функции MinHook
// Для использования нужно подключить библиотеку MinHook

namespace HookCore {

// Статус MinHook
enum class MinHookStatus {
    NotInitialized,
    Initialized,
    HookCreated,
    HookEnabled,
    Error
};

// Обёртка для MinHook (для сравнения с собственной реализацией)
class MinHookWrapper {
public:
    static MinHookWrapper& getInstance();
    
    // Инициализация MinHook
    bool initialize();
    void shutdown();
    
    // Создание хука
    template<typename T>
    bool createHook(T* target, T* detour, T** original) {
        // Здесь должен быть вызов MH_CreateHook
        // Для демонстрации - заглушка
        (void)target;
        (void)detour;
        (void)original;
        
        if (!initialized_) {
            return false;
        }
        
        status_ = MinHookStatus::HookCreated;
        return true;
    }
    
    // Включение хука
    bool enableHook(void* target);
    
    // Выключение хука
    bool disableHook(void* target);
    
    // Статус
    MinHookStatus getStatus() const { return status_; }
    bool isInitialized() const { return initialized_; }
    
    // Сравнение с собственной реализацией
    struct ComparisonResult {
        bool ownImplementation = true;
        bool minHookAvailable = false;
        std::string notes;
    };
    
    static ComparisonResult compare();

private:
    MinHookWrapper() = default;
    ~MinHookWrapper() = default;
    
    bool initialized_ = false;
    MinHookStatus status_ = MinHookStatus::NotInitialized;
};

} // namespace HookCore
