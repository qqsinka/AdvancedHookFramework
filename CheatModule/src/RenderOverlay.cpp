#include "RenderOverlay.h"

namespace CheatModule {

void RenderOverlayImpl::addLine(const std::string& text) {
    RenderOverlay::getInstance().addLine(text);
}

void RenderOverlayImpl::clearLines() {
    RenderOverlay::getInstance().clearLines();
}

const std::vector<std::string>& RenderOverlayImpl::getLines() {
    return RenderOverlay::getInstance().overlayLines_;
}

bool RenderOverlayImpl::isEnabled() {
    return RenderOverlay::getInstance().isEnabled();
}

void RenderOverlayImpl::setEnabled(bool enabled) {
    if (enabled) {
        RenderOverlay::getInstance().enable();
    } else {
        RenderOverlay::getInstance().disable();
    }
}

} // namespace CheatModule
