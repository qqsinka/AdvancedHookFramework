#include "CheatModule.h"
#include "HookCore.h"
#include <iostream>

using namespace HookCore;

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
    
    std::cout << "[CheatModule] Инициализация чит-модуля..." << std::endl;
    
    // Инициализируем HookCore
    HookCore::initialize();
    
    // Находим функции через pattern scanning
    auto& scanner = PatternScanner::getInstance();
    
    // Pattern для ApplyDamage (ищем в EngineSim)
    // Это примерный паттерн - в реальной игре нужно подбирать
    // Для демонстрации используем прямой поиск по имени (в реальности - pattern)
    applyDamageFunc_ = reinterpret_cast<void*>(
        GetProcAddress(GetModuleHandleW(L"EngineSim.exe"), "?applyDamage@GameEngine@Engine@@QE_NPEAVEntity@2@M@Z")
    );
    
    // Pattern для RenderFrame
    renderFrameFunc_ = reinterpret_cast<void*>(
        GetProcAddress(GetModuleHandleW(L"EngineSim.exe"), "?renderFrame@GameEngine@Engine@@QEAAXXZ")
    );
    
    std::cout << "[CheatModule] ApplyDamage: " << applyDamageFunc_ << std::endl;
    std::cout << "[CheatModule] RenderFrame: " << renderFrameFunc_ << std::endl;
    
    // Инициализируем читы
    GodMode::getInstance().initialize();
    SpeedHack::getInstance().initialize();
    RenderOverlay::getInstance().initialize();
    
    // Инициализируем обработчик ввода
    InputHandler::getInstance().initialize();
    
    // Регистрируем горячие клавиши
    InputHandler::getInstance().registerHotkey(0x70, [] {  // F1
        GodMode::getInstance().toggle();
        std::cout << "[CheatModule] God Mode: " 
                  << (GodMode::getInstance().isEnabled() ? "ON" : "OFF") << std::endl;
    });
    
    InputHandler::getInstance().registerHotkey(0x71, [] {  // F2
        SpeedHack::getInstance().toggle();
        std::cout << "[CheatModule] Speed Hack: " 
                  << (SpeedHack::getInstance().isEnabled() ? "ON" : "OFF") << std::endl;
    });
    
    InputHandler::getInstance().registerHotkey(0x72, [] {  // F3
        RenderOverlay::getInstance().toggle();
        std::cout << "[CheatModule] Render Overlay: " 
                  << (RenderOverlay::getInstance().isEnabled() ? "ON" : "OFF") << std::endl;
    });
    
    InputHandler::getInstance().registerHotkey(0x73, [] {  // F4
        // Быстрое переключение всех читов
        auto& gm = GodMode::getInstance();
        auto& sh = SpeedHack::getInstance();
        auto& ro = RenderOverlay::getInstance();
        
        bool newState = !gm.isEnabled();
        gm.setEnabled(newState);
        sh.setEnabled(newState);
        ro.setEnabled(newState);
        
        std::cout << "[CheatModule] Все читы: " << (newState ? "ON" : "OFF") << std::endl;
    });
    
    initialized_ = true;
    std::cout << "[CheatModule] Инициализация завершена" << std::endl;
    std::cout << "[CheatModule] F1 - God Mode, F2 - Speed Hack, F3 - Overlay, F4 - All" << std::endl;
    
    return true;
}

void CheatModule::shutdown() {
    std::cout << "[CheatModule] Завершение работы..." << std::endl;
    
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
    if (status_.initialized) {
        return true;
    }
    
    std::cout << "[GodMode] Инициализация..." << std::endl;
    
    // Находим функцию ApplyDamage через pattern scanning
    auto& scanner = PatternScanner::getInstance();
    
    // Для демонстрации - ищем в текущем процессе
    // В реальности нужно подбирать паттерн под конкретную игру
    // Пример паттерна для x64: "48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC 20"
    auto result = scanner.findPattern(L"EngineSim.exe", "48 8B ?? ?? ?? ?? ?? 48 85 ?? 74 ?? 48 8B ?? ?? ?? ?? ?? 48 8B ?? ?? ?? ?? ??");
    
    if (result.valid()) {
        originalApplyDamage_ = result.address;
        std::cout << "[GodMode] ApplyDamage найдена: " << originalApplyDamage_ << std::endl;
        status_.initialized = true;
    } else {
        std::cerr << "[GodMode] Не удалось найти ApplyDamage" << std::endl;
        status_.lastError = "ApplyDamage not found";
    }
    
    return status_.initialized;
}

void GodMode::shutdown() {
    if (status_.enabled) {
        disable();
    }
    status_.initialized = false;
}

bool GodMode::enable() {
    if (status_.enabled) {
        return true;
    }
    
    std::cout << "[GodMode] Включён" << std::endl;
    status_.enabled = true;
    status_.lastError.clear();
    
    return true;
}

bool GodMode::disable() {
    if (!status_.enabled) {
        return true;
    }
    
    std::cout << "[GodMode] Выключен" << std::endl;
    status_.enabled = false;
    
    return true;
}

bool GodMode::toggle() {
    return status_.enabled ? disable() : enable();
}

bool __fastcall GodMode::ApplyDamage_Hook(void* entity, float amount) {
    // Если god mode включен - игнорируем урон
    if (GodMode::getInstance().isEnabled()) {
        return false;  // Урон не применён
    }
    
    // Иначе вызываем оригинальную функцию
    auto original = reinterpret_cast<bool(__fastcall*)(void*, float)>(
        GodMode::getInstance().originalApplyDamage_
    );
    
    if (original) {
        return original(entity, amount);
    }
    
    return false;
}

// ==================== Speed Hack ====================

SpeedHack& SpeedHack::getInstance() {
    static SpeedHack instance;
    return instance;
}

bool SpeedHack::initialize() {
    if (status_.initialized) {
        return true;
    }
    
    std::cout << "[SpeedHack] Инициализация..." << std::endl;
    
    // Здесь можно найти функцию обновления движения через pattern scanning
    status_.initialized = true;
    
    return true;
}

void SpeedHack::shutdown() {
    if (status_.enabled) {
        disable();
    }
    status_.initialized = false;
}

bool SpeedHack::enable() {
    if (status_.enabled) {
        return true;
    }
    
    std::cout << "[SpeedHack] Включён (множитель: " << multiplier_ << "x)" << std::endl;
    status_.enabled = true;
    
    return true;
}

bool SpeedHack::disable() {
    if (!status_.enabled) {
        return true;
    }
    
    std::cout << "[SpeedHack] Выключен" << std::endl;
    status_.enabled = false;
    
    return true;
}

bool SpeedHack::toggle() {
    return status_.enabled ? disable() : enable();
}

void SpeedHack::setSpeedMultiplier(float multiplier) {
    if (multiplier < 0.1f) multiplier = 0.1f;
    if (multiplier > 10.0f) multiplier = 10.0f;
    multiplier_ = multiplier;
}

void __fastcall SpeedHack::MovementUpdate_Hook(void* component, float deltaTime) {
    // Применяем множитель скорости
    float originalMultiplier = SpeedHack::getInstance().multiplier_;
    
    if (SpeedHack::getInstance().isEnabled()) {
        // Увеличиваем скорость
        deltaTime *= originalMultiplier;
    }
    
    // Вызываем оригинальную функцию
    auto original = reinterpret_cast<void(__fastcall*)(void*, float)>(
        SpeedHack::getInstance().originalMovementUpdate_
    );
    
    if (original) {
        original(component, deltaTime);
    }
}

// ==================== Render Overlay ====================

RenderOverlay& RenderOverlay::getInstance() {
    static RenderOverlay instance;
    return instance;
}

bool RenderOverlay::initialize() {
    if (status_.initialized) {
        return true;
    }
    
    std::cout << "[RenderOverlay] Инициализация..." << std::endl;
    
    status_.initialized = true;
    
    return true;
}

void RenderOverlay::shutdown() {
    if (status_.enabled) {
        disable();
    }
    clearLines();
    status_.initialized = false;
}

bool RenderOverlay::enable() {
    if (status_.enabled) {
        return true;
    }
    
    std::cout << "[RenderOverlay] Включён" << std::endl;
    status_.enabled = true;
    
    // Добавляем приветственное сообщение
    addLine("=== Cheat Menu ===");
    addLine("F1: God Mode");
    addLine("F2: Speed Hack");
    addLine("F3: Toggle Overlay");
    
    return true;
}

bool RenderOverlay::disable() {
    if (!status_.enabled) {
        return true;
    }
    
    std::cout << "[RenderOverlay] Выключен" << std::endl;
    status_.enabled = false;
    
    return true;
}

bool RenderOverlay::toggle() {
    return status_.enabled ? disable() : enable();
}

void RenderOverlay::addLine(const std::string& text) {
    overlayLines_.push_back(text);
}

void RenderOverlay::clearLines() {
    overlayLines_.clear();
}

void __fastcall RenderOverlay::RenderFrame_Hook() {
    // Вызываем оригинальную функцию рендера
    auto original = reinterpret_cast<void(__fastcall*)()>(
        RenderOverlay::getInstance().originalRenderFrame_
    );
    
    if (original) {
        original();
    }
    
    // Если overlay включен - добавляем текст
    if (RenderOverlay::getInstance().isEnabled()) {
        const auto& lines = RenderOverlay::getInstance().overlayLines_;
        
        std::cout << "\n[Overlay] ";
        for (const auto& line : lines) {
            std::cout << line << " | ";
        }
        std::cout << std::endl;
    }
}

// ==================== Input Handler ====================

InputHandler& InputHandler::getInstance() {
    static InputHandler instance;
    return instance;
}

bool InputHandler::initialize() {
    if (enabled_) {
        return true;
    }
    
    std::cout << "[InputHandler] Инициализация..." << std::endl;
    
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
