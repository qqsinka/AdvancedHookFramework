#include "GodMode.h"

namespace CheatModule {

bool GodModeImpl::isEnabled() {
    return GodMode::getInstance().isEnabled();
}

void GodModeImpl::setEnabled(bool enabled) {
    if (enabled) {
        GodMode::getInstance().enable();
    } else {
        GodMode::getInstance().disable();
    }
}

} // namespace CheatModule
