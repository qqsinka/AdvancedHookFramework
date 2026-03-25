#include "SpeedHack.h"

namespace CheatModule {

float SpeedHackImpl::getMultiplier() {
    return SpeedHack::getInstance().getSpeedMultiplier();
}

void SpeedHackImpl::setMultiplier(float multiplier) {
    SpeedHack::getInstance().setSpeedMultiplier(multiplier);
}

bool SpeedHackImpl::isEnabled() {
    return SpeedHack::getInstance().isEnabled();
}

void SpeedHackImpl::setEnabled(bool enabled) {
    if (enabled) {
        SpeedHack::getInstance().enable();
    } else {
        SpeedHack::getInstance().disable();
    }
}

} // namespace CheatModule
