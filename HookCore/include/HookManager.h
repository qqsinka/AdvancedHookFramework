#pragma once

#include "TrampolineHook.h"
#include <unordered_map>
#include <string>
#include <memory>
#include <functional>

namespace HookCore {

// Типы хуков для менеджера
enum class HookType {
    Trampoline,
    MinHook,      // Для сравнения с библиотекой
    Detour
};

// Информация о хуке
struct HookInfo {
    std::string name;
    HookType type;
    void* targetAddress = nullptr;
    void* hookAddress = nullptr;
    bool enabled = false;
    std::unique_ptr<TrampolineHook> trampolineHook;
};

// Менеджер хуков - управление всеми хуками
class HookManager {
public:
    static HookManager& getInstance();
    
    // === Управление хуками ===
    
    // Добавить хук (trampoline)
    bool addTrampolineHook(const std::string& name, void* target, void* hookFunc, size_t hookLength = 14);
    
    // Включить хук
    bool enableHook(const std::string& name);
    
    // Выключить хук
    bool disableHook(const std::string& name);
    
    // Переключить состояние хука
    bool toggleHook(const std::string& name);
    
    // Удалить хук
    bool removeHook(const std::string& name);
    
    // === Массовое управление ===
    
    // Включить все хуки
    void enableAll();
    
    // Выключить все хуки
    void disableAll();
    
    // Удалить все хуки
    void removeAll();
    
    // === Информация ===
    
    // Получить информацию о хуке
    HookInfo* getHookInfo(const std::string& name);
    
    // Получить список всех хуков
    const std::unordered_map<std::string, HookInfo>& getAllHooks() const { return hooks_; }
    
    // Статистика
    size_t getHookCount() const { return hooks_.size(); }
    size_t getEnabledCount() const;
    
    // === Состояние менеджера ===
    
    bool isInitialized() const { return initialized_; }
    void shutdown();

private:
    HookManager() = default;
    ~HookManager();
    
    std::unordered_map<std::string, HookInfo> hooks_;
    bool initialized_ = false;
};

// RAII для автоматического удаления хуков
class ScopedHook {
public:
    ScopedHook(const std::string& name, void* target, void* hookFunc, size_t hookLength = 14);
    ~ScopedHook();
    
    bool isValid() const { return valid_; }
    const std::string& getName() const { return name_; }
    
    bool enable() { return HookManager::getInstance().enableHook(name_); }
    bool disable() { return HookManager::getInstance().disableHook(name_); }
    bool toggle() { return HookManager::getInstance().toggleHook(name_); }

private:
    std::string name_;
    bool valid_ = false;
};

} // namespace HookCore
