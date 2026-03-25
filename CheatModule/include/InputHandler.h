#pragma once

#include <windows.h>
#include <functional>

namespace CheatModule {

// Input Handler - обработка горячих клавиш
class InputHandler {
public:
    using KeyCallback = std::function<void()>;
    
    static InputHandler& getInstance();
    
    bool initialize();
    void shutdown();
    void processInput();
    
    void registerHotkey(BYTE keyCode, KeyCallback callback);
    void unregisterHotkey(BYTE keyCode);
    
    bool isEnabled() const { return enabled_; }

private:
    InputHandler() = default;
    ~InputHandler() = default;
    
    bool enabled_ = false;
    bool keyStates[256] = {false};
    KeyCallback hotkeyCallbacks[256];
};

} // namespace CheatModule
