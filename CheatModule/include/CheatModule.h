#pragma once

#include <windows.h>
#include <string>
#include <functional>

// Вперёд объявляем типы из EngineSim
namespace Engine {
    class Entity;
}

namespace CheatModule {

// Статус чита
struct CheatStatus {
    bool enabled = false;
    bool initialized = false;
    std::string lastError;
};

// ==================== God Mode ====================

class GodMode {
public:
    static GodMode& getInstance();
    
    bool initialize();
    void shutdown();
    
    // Включить/выключить
    bool enable();
    bool disable();
    bool toggle();
    
    // Статус
    bool isEnabled() const { return status_.enabled; }
    const CheatStatus& getStatus() const { return status_; }
    
    // Hook-функция (перехватывает урон)
    static bool __fastcall ApplyDamage_Hook(void* entity, float amount);

private:
    GodMode() = default;
    ~GodMode() = default;
    
    CheatStatus status_;
    void* originalApplyDamage_ = nullptr;
};

// ==================== Speed Hack ====================

class SpeedHack {
public:
    static SpeedHack& getInstance();
    
    bool initialize();
    void shutdown();
    
    // Включить/выключить
    bool enable();
    bool disable();
    bool toggle();
    
    // Настройка множителя скорости
    void setSpeedMultiplier(float multiplier);
    float getSpeedMultiplier() const { return multiplier_; }
    
    // Статус
    bool isEnabled() const { return status_.enabled; }
    const CheatStatus& getStatus() const { return status_; }
    
    // Hook-функция (перехватывает обновление движения)
    static void __fastcall MovementUpdate_Hook(void* component, float deltaTime);

private:
    SpeedHack() = default;
    ~SpeedHack() = default;
    
    CheatStatus status_;
    float multiplier_ = 2.0f;  // По умолчанию 2x скорость
    void* originalMovementUpdate_ = nullptr;
};

// ==================== Render Overlay ====================

class RenderOverlay {
public:
    static RenderOverlay& getInstance();
    
    bool initialize();
    void shutdown();
    
    // Включить/выключить
    bool enable();
    bool disable();
    bool toggle();
    
    // Статус
    bool isEnabled() const { return status_.enabled; }
    const CheatStatus& getStatus() const { return status_; }
    
    // Добавить текст для отображения
    void addLine(const std::string& text);
    void clearLines();
    
    // Hook-функция (перехватывает рендер)
    static void __fastcall RenderFrame_Hook();

private:
    RenderOverlay() = default;
    ~RenderOverlay() = default;
    
    CheatStatus status_;
    std::vector<std::string> overlayLines_;
    void* originalRenderFrame_ = nullptr;
};

// ==================== Input Handler (Toggle) ====================

class InputHandler {
public:
    static InputHandler& getInstance();
    
    bool initialize();
    void shutdown();
    
    // Обработка ввода (вызывать в цикле)
    void processInput();
    
    // Регистрация горячей клавиши
    using KeyCallback = std::function<void()>;
    void registerHotkey(BYTE keyCode, KeyCallback callback);
    void unregisterHotkey(BYTE keyCode);
    
    // Статус
    bool isEnabled() const { return enabled_; }

private:
    InputHandler() = default;
    ~InputHandler() = default;
    
    bool enabled_ = false;
    bool keyStates[256] = {false};
    std::function<void()> hotkeyCallbacks[256];
};

// ==================== Cheat Module (главный класс) ====================

class CheatModule {
public:
    static CheatModule& getInstance();
    
    // Инициализация (поиск функций через pattern scanning)
    bool initialize();
    void shutdown();
    
    // Быстрый доступ к читам
    GodMode& godMode() { return GodMode::getInstance(); }
    SpeedHack& speedHack() { return SpeedHack::getInstance(); }
    RenderOverlay& renderOverlay() { return RenderOverlay::getInstance(); }
    InputHandler& inputHandler() { return InputHandler::getInstance(); }
    
    // Статус
    bool isInitialized() const { return initialized_; }
    
    // Включить/выключить все читы
    void enableAll();
    void disableAll();

private:
    CheatModule() = default;
    ~CheatModule() = default;
    
    bool initialized_ = false;
    
    // Найденные адреса функций
    void* applyDamageFunc_ = nullptr;
    void* movementUpdateFunc_ = nullptr;
    void* renderFrameFunc_ = nullptr;
};

} // namespace CheatModule
