#pragma once

#include <windows.h>
#include <string>
#include <vector>

namespace CheatModule {

// Render Overlay - отображение текста
class RenderOverlay {
public:
    static RenderOverlay& getInstance();
    
    bool initialize();
    void shutdown();
    bool enable();
    bool disable();
    bool toggle();
    bool isEnabled() const { return enabled_; }
    void setEnabled(bool enabled) { enabled_ = enabled; }
    
    void addLine(const std::string& text);
    void clearLines();
    const std::vector<std::string>& getLines() const { return lines_; }

private:
    RenderOverlay() = default;
    ~RenderOverlay() = default;
    
    bool enabled_ = false;
    bool initialized_ = false;
    std::vector<std::string> lines_;
};

} // namespace CheatModule
