#include "InputHandler.h"

namespace CheatModule {

void InputHandlerImpl::registerHotkey(BYTE keyCode, KeyCallback callback) {
    InputHandler::getInstance().registerHotkey(keyCode, callback);
}

void InputHandlerImpl::unregisterHotkey(BYTE keyCode) {
    InputHandler::getInstance().unregisterHotkey(keyCode);
}

void InputHandlerImpl::processKey(BYTE keyCode, bool isPressed) {
    (void)keyCode;
    (void)isPressed;
    // Обработка в главном InputHandler
}

bool InputHandlerImpl::isEnabled() {
    return InputHandler::getInstance().isEnabled();
}

void InputHandlerImpl::setEnabled(bool enabled) {
    InputHandler::getInstance().enabled_ = enabled;
}

} // namespace CheatModule
