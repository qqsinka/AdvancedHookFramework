#include "HookCore.h"
#include <iostream>

namespace HookCore {

void initialize() {
    std::cout << "╔═══════════════════════════════════════════╗" << std::endl;
    std::cout << "║   HookCore v" << Version::getString() << " - Advanced Hook Framework   ║" << std::endl;
    std::cout << "║   Pattern Scanner + Trampoline Hooks      ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════════╝" << std::endl;
    
    // Инициализация менеджера хуков
    HookManager::getInstance();
    
    std::cout << "[HookCore] Инициализация завершена" << std::endl;
}

void shutdown() {
    HookManager::getInstance().shutdown();
    std::cout << "[HookCore] Завершение работы" << std::endl;
}

} // namespace HookCore

// ==================== C-стиль экспорта ====================

extern "C" {

__declspec(dllexport) bool HookCore_Initialize() {
    HookCore::initialize();
    return true;
}

__declspec(dllexport) void HookCore_Shutdown() {
    HookCore::shutdown();
}

__declspec(dllexport) void* HookCore_FindPattern(const wchar_t* moduleName, const char* pattern) {
    auto result = HookCore::PatternScanner::getInstance().findPattern(moduleName, pattern);
    return result.address;
}

__declspec(dllexport) bool HookCore_AddTrampoline(const char* name, void* target, void* hook) {
    return HookCore::HookManager::getInstance().addTrampolineHook(name, target, hook);
}

__declspec(dllexport) bool HookCore_EnableHook(const char* name) {
    return HookCore::HookManager::getInstance().enableHook(name);
}

__declspec(dllexport) bool HookCore_DisableHook(const char* name) {
    return HookCore::HookManager::getInstance().disableHook(name);
}

__declspec(dllexport) size_t HookCore_GetHookCount() {
    return HookCore::HookManager::getInstance().getHookCount();
}

}
