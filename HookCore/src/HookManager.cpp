#include "HookManager.h"
#include <iostream>
#include <algorithm>

namespace HookCore {

// ==================== HookManager ====================

HookManager& HookManager::getInstance() {
    static HookManager instance;
    return instance;
}

HookManager::~HookManager() {
    shutdown();
}

bool HookManager::addTrampolineHook(const std::string& name, void* target, void* hookFunc, size_t hookLength) {
    if (hooks_.find(name) != hooks_.end()) {
        std::cerr << "[HookManager] Хук с именем '" << name << "' уже существует" << std::endl;
        return false;
    }
    
    HookInfo info;
    info.name = name;
    info.type = HookType::Trampoline;
    info.targetAddress = target;
    info.hookAddress = hookFunc;
    info.enabled = false;
    
    // Создаём trampoline hook
    info.trampolineHook = std::make_unique<TrampolineHook>();
    info.trampolineHook->setTarget(target);
    info.trampolineHook->setHookFunction(hookFunc);
    info.trampolineHook->setHookLength(hookLength);
    
    // Устанавливаем хук
    auto result = info.trampolineHook->install();
    
    if (!result.isSuccess()) {
        std::cerr << "[HookManager] Ошибка установки хука '" << name << "': " << result.errorMessage << std::endl;
        return false;
    }
    
    hooks_[name] = std::move(info);
    initialized_ = true;
    
    std::cout << "[HookManager] Добавлен хук: " << name << std::endl;
    
    return true;
}

bool HookManager::enableHook(const std::string& name) {
    auto it = hooks_.find(name);
    if (it == hooks_.end()) {
        std::cerr << "[HookManager] Хук '" << name << "' не найден" << std::endl;
        return false;
    }
    
    HookInfo& info = it->second;
    
    if (info.enabled) {
        return true;  // Уже включён
    }
    
    if (info.type == HookType::Trampoline && info.trampolineHook) {
        if (!info.trampolineHook->enable()) {
            std::cerr << "[HookManager] Ошибка включения хука '" << name << "'" << std::endl;
            return false;
        }
    }
    
    info.enabled = true;
    std::cout << "[HookManager] Хук '" << name << "' включён" << std::endl;
    
    return true;
}

bool HookManager::disableHook(const std::string& name) {
    auto it = hooks_.find(name);
    if (it == hooks_.end()) {
        std::cerr << "[HookManager] Хук '" << name << "' не найден" << std::endl;
        return false;
    }
    
    HookInfo& info = it->second;
    
    if (!info.enabled) {
        return true;  // Уже выключен
    }
    
    if (info.type == HookType::Trampoline && info.trampolineHook) {
        if (!info.trampolineHook->disable()) {
            std::cerr << "[HookManager] Ошибка выключения хука '" << name << "'" << std::endl;
            return false;
        }
    }
    
    info.enabled = false;
    std::cout << "[HookManager] Хук '" << name << "' выключен" << std::endl;
    
    return true;
}

bool HookManager::toggleHook(const std::string& name) {
    auto it = hooks_.find(name);
    if (it == hooks_.end()) {
        return false;
    }
    
    HookInfo& info = it->second;
    
    if (info.enabled) {
        return disableHook(name);
    } else {
        return enableHook(name);
    }
}

bool HookManager::removeHook(const std::string& name) {
    auto it = hooks_.find(name);
    if (it == hooks_.end()) {
        return false;
    }
    
    // Сначала выключаем хук
    disableHook(name);
    
    // Удаляем из списка
    hooks_.erase(it);
    
    std::cout << "[HookManager] Хук '" << name << "' удалён" << std::endl;
    
    return true;
}

void HookManager::enableAll() {
    for (auto& [name, info] : hooks_) {
        enableHook(name);
    }
}

void HookManager::disableAll() {
    for (auto& [name, info] : hooks_) {
        disableHook(name);
    }
}

void HookManager::removeAll() {
    std::vector<std::string> names;
    for (const auto& [name, info] : hooks_) {
        names.push_back(name);
    }
    
    for (const auto& name : names) {
        removeHook(name);
    }
    
    hooks_.clear();
}

HookInfo* HookManager::getHookInfo(const std::string& name) {
    auto it = hooks_.find(name);
    if (it == hooks_.end()) {
        return nullptr;
    }
    return &it->second;
}

size_t HookManager::getEnabledCount() const {
    size_t count = 0;
    for (const auto& [name, info] : hooks_) {
        if (info.enabled) {
            count++;
        }
    }
    return count;
}

void HookManager::shutdown() {
    std::cout << "[HookManager] Завершение работы, хуков: " << hooks_.size() << std::endl;
    
    removeAll();
    initialized_ = false;
}

// ==================== ScopedHook ====================

ScopedHook::ScopedHook(const std::string& name, void* target, void* hookFunc, size_t hookLength)
    : name_(name) {
    valid_ = HookManager::getInstance().addTrampolineHook(name, target, hookFunc, hookLength);
}

ScopedHook::~ScopedHook() {
    if (valid_) {
        HookManager::getInstance().removeHook(name_);
    }
}

} // namespace HookCore
