#pragma once

#include "CheatModule.h"

namespace CheatModule {

// Speed Hack - ускорение движения
class SpeedHackImpl {
public:
    static float getMultiplier();
    static void setMultiplier(float multiplier);
    static bool isEnabled();
    static void setEnabled(bool enabled);
};

} // namespace CheatModule
