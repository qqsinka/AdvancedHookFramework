#include <windows.h>
#include <iostream>

// Точка входа для DLL
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH: {
        // DLL загружена в процесс
        DisableThreadLibraryCalls(hModule);
        
        std::cout << "\n";
        std::cout << "╔════════════════════════════════════════════════════════╗\n";
        std::cout << "║           CheatModule DLL загружена!                   ║\n";
        std::cout << "╚════════════════════════════════════════════════════════╝\n";
        std::cout << "\n";
        
        // Инициализация чит-модуля
        // (будет вызвана при первом обращении)
        break;
    }
    
    case DLL_PROCESS_DETACH: {
        // DLL выгружается из процесса
        std::cout << "\n[CheatModule] Выгрузка DLL...\n";
        break;
    }
    
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    }
    
    return TRUE;
}
