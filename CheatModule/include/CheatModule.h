#pragma once

#include <windows.h>
#include <string>

#include "GodMode.h"
#include "SpeedHack.h"
#include "RenderOverlay.h"
#include "InputHandler.h"

namespace CheatModule {

// Главный класс модуля
class CheatModule {
public:
    static CheatModule& getInstance();
    
    bool initialize();
    void shutdown();
    
    // Доступ к компонентам
    GodMode& godMode() { return GodMode::getInstance(); }
    SpeedHack& speedHack() { return SpeedHack::getInstance(); }
    RenderOverlay& renderOverlay() { return RenderOverlay::getInstance(); }
    InputHandler& inputHandler() { return InputHandler::getInstance(); }
    
    bool isInitialized() const { return initialized_; }
    
    void enableAll();
    void disableAll();

private:
    CheatModule() = default;
    ~CheatModule() = default;
    
    bool initialized_ = false;
};

} // namespace CheatModule
