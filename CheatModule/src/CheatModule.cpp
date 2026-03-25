#include "CheatModule.h"
#include <iostream>

namespace CheatModule {

// ==================== CheatModule ====================

CheatModule& CheatModule::getInstance() {
    static CheatModule instance;
    return instance;
}

bool CheatModule::initialize() {
    if (initialized_) {
        return true;
    }
    
    std::cout << "[CheatModule] Инициализация...\n";
    
    // Инициализируем все компоненты
    GodMode::getInstance().initialize();
    SpeedHack::getInstance().initialize();
    RenderOverlay::getInstance().initialize();
    InputHandler::getInstance().initialize();
    
    // Регистрируем горячие клавиши
    auto& input = InputHandler::getInstance();
    
    input.registerHotkey(0x70, [] {  // F1
        GodMode::getInstance().toggle();
        std::cout << "[CheatModule] God Mode: " 
                  << (GodMode::getInstance().isEnabled() ? "ON" : "OFF") << "\n";
    });
    
    input.registerHotkey(0x71, [] {  // F2
        SpeedHack::getInstance().toggle();
        std::cout << "[CheatModule] Speed Hack: " 
                  << (SpeedHack::getInstance().isEnabled() ? "ON" : "OFF") << "\n";
    });
    
    input.registerHotkey(0x72, [] {  // F3
        RenderOverlay::getInstance().toggle();
        std::cout << "[CheatModule] Render Overlay: " 
                  << (RenderOverlay::getInstance().isEnabled() ? "ON" : "OFF") << "\n";
    });
    
    input.registerHotkey(0x73, [] {  // F4
        auto& gm = GodMode::getInstance();
        auto& sh = SpeedHack::getInstance();
        auto& ro = RenderOverlay::getInstance();
        
        bool newState = !gm.isEnabled();
        gm.setEnabled(newState);
        sh.setEnabled(newState);
        ro.setEnabled(newState);
        
        std::cout << "[CheatModule] All cheats: " << (newState ? "ON" : "OFF") << "\n";
    });
    
    initialized_ = true;
    std::cout << "[CheatModule] Готово! F1-F4 для управления\n";
    
    return true;
}

void CheatModule::shutdown() {
    std::cout << "[CheatModule] Завершение работы...\n";
    
    GodMode::getInstance().shutdown();
    SpeedHack::getInstance().shutdown();
    RenderOverlay::getInstance().shutdown();
    InputHandler::getInstance().shutdown();
    
    initialized_ = false;
}

void CheatModule::enableAll() {
    GodMode::getInstance().enable();
    SpeedHack::getInstance().enable();
    RenderOverlay::getInstance().enable();
}

void CheatModule::disableAll() {
    GodMode::getInstance().disable();
    SpeedHack::getInstance().disable();
    RenderOverlay::getInstance().disable();
}

// ==================== God Mode ====================

GodMode& GodMode::getInstance() {
    static GodMode instance;
    return instance;
}

bool GodMode::initialize() {
    if (initialized_) return true;
    
    std::cout << "[GodMode] Инициализация...\n";
    initialized_ = true;
    return true;
}

void GodMode::shutdown() {
    if (enabled_) disable();
    initialized_ = false;
}

bool GodMode::enable() {
    enabled_ = true;
    std::cout << "[GodMode] Включён\n";
    return true;
}

bool GodMode::disable() {
    enabled_ = false;
    std::cout << "[GodMode] Выключен\n";
    return true;
}

bool GodMode::toggle() {
    return enabled_ ? disable() : enable();
}

bool __fastcall GodMode::ApplyDamage_Hook(void* entity, float amount) {
    (void)entity;
    (void)amount;
    
    // Если god mode включен - игнорируем урон
    if (GodMode::getInstance().isEnabled()) {
        return false;  // Урон не применён
    }
    
    // Иначе вызываем оригинал (если есть)
    auto original = reinterpret_cast<bool(__fastcall*)(void*, float)>(
        GodMode::getInstance().originalApplyDamage_
    );
    
    return original ? original(entity, amount) : false;
}

// ==================== Speed Hack ====================

SpeedHack& SpeedHack::getInstance() {
    static SpeedHack instance;
    return instance;
}

bool SpeedHack::initialize() {
    if (initialized_) return true;
    
    std::cout << "[SpeedHack] Инициализация...\n";
    initialized_ = true;
    return true;
}

void SpeedHack::shutdown() {
    if (enabled_) disable();
    initialized_ = false;
}

bool SpeedHack::enable() {
    enabled_ = true;
    std::cout << "[SpeedHack] Включён (x" << multiplier_ << ")\n";
    return true;
}

bool SpeedHack::disable() {
    enabled_ = false;
    std::cout << "[SpeedHack] Выключен\n";
    return true;
}

bool SpeedHack::toggle() {
    return enabled_ ? disable() : enable();
}

// ==================== Render Overlay ====================

RenderOverlay& RenderOverlay::getInstance() {
    static RenderOverlay instance;
    return instance;
}

bool RenderOverlay::initialize() {
    if (initialized_) return true;
    
    std::cout << "[RenderOverlay] Инициализация...\n";
    initialized_ = true;
    return true;
}

void RenderOverlay::shutdown() {
    if (enabled_) disable();
    clearLines();
    initialized_ = false;
}

bool RenderOverlay::enable() {
    enabled_ = true;
    std::cout << "[RenderOverlay] Включён\n";
    
    // Добавляем приветственные строки
    lines_.clear();
    lines_.push_back("=== Cheat Menu ===");
    lines_.push_back("F1: God Mode");
    lines_.push_back("F2: Speed Hack");
    lines_.push_back("F3: Toggle Overlay");
    lines_.push_back("F4: All");
    
    return true;
}

bool RenderOverlay::disable() {
    enabled_ = false;
    std::cout << "[RenderOverlay] Выключен\n";
    return true;
}

bool RenderOverlay::toggle() {
    return enabled_ ? disable() : enable();
}

void RenderOverlay::addLine(const std::string& text) {
    lines_.push_back(text);
}

void RenderOverlay::clearLines() {
    lines_.clear();
}

// ==================== Input Handler ====================

InputHandler& InputHandler::getInstance() {
    static InputHandler instance;
    return instance;
}

bool InputHandler::initialize() {
    if (enabled_) return true;
    
    std::cout << "[InputHandler] Инициализация...\n";
    enabled_ = true;
    return true;
}

void InputHandler::shutdown() {
    enabled_ = false;
}

void InputHandler::processInput() {
    if (!enabled_) return;
    
    // Опрос клавиатуры
    for (BYTE i = 0; i < 255; i++) {
        bool isPressed = (GetAsyncKeyState(i) & 0x8000) != 0;
        
        if (isPressed && !keyStates[i]) {
            // Нажатие клавиши
            if (hotkeyCallbacks[i]) {
                hotkeyCallbacks[i]();
            }
        }
        
        keyStates[i] = isPressed;
    }
}

void InputHandler::registerHotkey(BYTE keyCode, KeyCallback callback) {
    if (keyCode < 256) {
        hotkeyCallbacks[keyCode] = callback;
    }
}

void InputHandler::unregisterHotkey(BYTE keyCode) {
    if (keyCode < 256) {
        hotkeyCallbacks[keyCode] = nullptr;
    }
}

} // namespace CheatModule
