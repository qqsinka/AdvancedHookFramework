#include <windows.h>
#include <iostream>

#include "CheatModule.h"

// Функция для инициализации в отдельном потоке
static DWORD WINAPI InitializeCheatModule(LPVOID lpParam) {
    (void)lpParam;
    CheatModule::CheatModule::getInstance().initialize();
    return 0;
}

// Точка входа для DLL
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH: {
        DisableThreadLibraryCalls(hModule);
        
        std::cout << "\n";
        std::cout << "╔════════════════════════════════════════════════════════╗\n";
        std::cout << "║           CheatModule DLL загружена!                   ║\n";
        std::cout << "╚════════════════════════════════════════════════════════╝\n";
        std::cout << "\n";
        
        // Инициализируем чит-модуль в отдельном потоке
        CreateThread(nullptr, 0, InitializeCheatModule, nullptr, 0, nullptr);
        
        break;
    }
    
    case DLL_PROCESS_DETACH: {
        std::cout << "\n[CheatModule] Выгрузка DLL...\n";
        CheatModule::CheatModule::getInstance().shutdown();
        break;
    }
    
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    }
    
    return TRUE;
}
