#pragma once

#include "CheatModule.h"
#include <functional>

namespace CheatModule {

// Input Handler - обработка горячих клавиш
class InputHandlerImpl {
public:
    using KeyCallback = std::function<void()>;
    
    static void registerHotkey(BYTE keyCode, KeyCallback callback);
    static void unregisterHotkey(BYTE keyCode);
    static void processKey(BYTE keyCode, bool isPressed);
    static bool isEnabled();
    static void setEnabled(bool enabled);
};

} // namespace CheatModule
