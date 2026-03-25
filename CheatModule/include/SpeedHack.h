#pragma once

#include <windows.h>
#include <string>

namespace CheatModule {

// Speed Hack - ускорение движения
class SpeedHack {
public:
    static SpeedHack& getInstance();
    
    bool initialize();
    void shutdown();
    bool enable();
    bool disable();
    bool toggle();
    bool isEnabled() const { return enabled_; }
    void setEnabled(bool enabled) { enabled_ = enabled; }
    
    void setSpeedMultiplier(float multiplier) { multiplier_ = multiplier; }
    float getSpeedMultiplier() const { return multiplier_; }

private:
    SpeedHack() = default;
    ~SpeedHack() = default;
    
    bool enabled_ = false;
    bool initialized_ = false;
    float multiplier_ = 2.0f;
};

} // namespace CheatModule
