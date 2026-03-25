#pragma once

// HookCore - ядро системы хуков
// Версия 1.0

#include <windows.h>
#include <string>
#include "PatternScanner.h"
#include "MemoryProtection.h"
#include "TrampolineHook.h"
#include "HookManager.h"
#include "HookTypes.h"

namespace HookCore {

// Инициализация (вызывается автоматически при загрузке DLL)
void initialize();

// Завершение
void shutdown();

// Версия
struct Version {
    static constexpr int Major = 1;
    static constexpr int Minor = 0;
    static constexpr int Patch = 0;
    
    static const char* getString() { return "1.0.0"; }
};

} // namespace HookCore

// Экспорт функций DLL
#ifdef HOOKCORE_EXPORTS
    #define HOOKCORE_API __declspec(dllexport)
#else
    #define HOOKCORE_API __declspec(dllimport)
#endif

// C-стиль экспорта для совместимости
extern "C" {
    HOOKCORE_API bool HookCore_Initialize();
    HOOKCORE_API void HookCore_Shutdown();
    HOOKCORE_API void* HookCore_FindPattern(const wchar_t* moduleName, const char* pattern);
    HOOKCORE_API bool HookCore_AddTrampoline(const char* name, void* target, void* hook);
    HOOKCORE_API bool HookCore_EnableHook(const char* name);
    HOOKCORE_API bool HookCore_DisableHook(const char* name);
    HOOKCORE_API size_t HookCore_GetHookCount();
}
