#pragma once

#include <windows.h>
#include <string>

namespace CheatModule {

// God Mode - бессмертие
class GodMode {
public:
    static GodMode& getInstance();
    
    bool initialize();
    void shutdown();
    bool enable();
    bool disable();
    bool toggle();
    bool isEnabled() const { return enabled_; }
    void setEnabled(bool enabled) { enabled_ = enabled; }
    
    // Hook функция
    static bool __fastcall ApplyDamage_Hook(void* entity, float amount);

private:
    GodMode() = default;
    ~GodMode() = default;
    
    bool enabled_ = false;
    bool initialized_ = false;
    void* originalApplyDamage_ = nullptr;
};

} // namespace CheatModule
