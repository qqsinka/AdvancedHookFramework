#pragma once

#include "CheatModule.h"

namespace CheatModule {

// Отдельные заголовки для каждого чита

// God Mode - бессмертие
class GodModeImpl {
public:
    static bool isEnabled();
    static void setEnabled(bool enabled);
};

// Speed Hack - ускорение
class SpeedHackImpl {
public:
    static float getMultiplier();
    static void setMultiplier(float multiplier);
};

// Render Overlay - отображение текста
class RenderOverlayImpl {
public:
    static void addLine(const char* text);
    static void render();
};

} // namespace CheatModule
