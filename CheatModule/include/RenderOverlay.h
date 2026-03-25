#pragma once

#include "CheatModule.h"
#include <vector>
#include <string>

namespace CheatModule {

// Render Overlay - отображение текста поверх игры
class RenderOverlayImpl {
public:
    static void addLine(const std::string& text);
    static void clearLines();
    static const std::vector<std::string>& getLines();
    static bool isEnabled();
    static void setEnabled(bool enabled);
};

} // namespace CheatModule
