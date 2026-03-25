#include "Injector.h"
#include <iostream>
#include <filesystem>

using namespace Injector;

void printHelp() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║          Advanced Hook Framework - Injector            ║\n";
    std::cout << "║                    v1.0                                ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
    std::cout << "Использование:\n";
    std::cout << "  Injector <process_name> <dll_path>  - Инжект DLL в процесс\n";
    std::cout << "  Injector --wait <process> <dll>     - Ждать запуска процесса\n";
    std::cout << "  Injector --list <process_name>      - Показать все процессы с именем\n";
    std::cout << "  Injector --help                     - Показать эту справку\n";
    std::cout << "\n";
    std::cout << "Примеры:\n";
    std::cout << "  Injector EngineSim.exe CheatModule.dll\n";
    std::cout << "  Injector --wait EngineSim.exe CheatModule.dll\n";
    std::cout << "\n";
}

int main(int argc, char* argv[]) {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║          Advanced Hook Framework - Injector            ║\n";
    std::cout << "║                    v1.0                                ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
    
    if (argc < 2) {
        printHelp();
        return 1;
    }
    
    std::string arg1 = argv[1];
    
    // --help
    if (arg1 == "--help" || arg1 == "-h") {
        printHelp();
        return 0;
    }
    
    // --list
    if (arg1 == "--list" || arg1 == "-l") {
        if (argc < 3) {
            std::cerr << "Ошибка: укажите имя процесса\n";
            return 1;
        }
        
        std::wstring processName = std::wstring(argv[2], argv[2] + strlen(argv[2]));
        auto processIds = DLLInjector::getAllProcessIdsByName(processName);
        
        if (processIds.empty()) {
            std::cout << "Процессы с именем '" << argv[2] << "' не найдены\n";
        } else {
            std::cout << "Найдено процессов: " << processIds.size() << "\n";
            for (DWORD pid : processIds) {
                std::cout << "  PID: " << pid << "\n";
            }
        }
        
        return 0;
    }
    
    // --wait
    bool waitForProcess = false;
    int argOffset = 0;
    
    if (arg1 == "--wait" || arg1 == "-w") {
        waitForProcess = true;
        argOffset = 1;
    }
    
    // Основной режим: инжект
    if (argc < 2 + argOffset + 1) {
        std::cerr << "Ошибка: укажите имя процесса и путь к DLL\n";
        printHelp();
        return 1;
    }
    
    std::wstring processName = std::wstring(argv[1 + argOffset], argv[1 + argOffset] + strlen(argv[1 + argOffset]));
    std::wstring dllPath = std::wstring(argv[2 + argOffset], argv[2 + argOffset] + strlen(argv[2 + argOffset]));
    
    // Получаем полный путь к DLL
    dllPath = Utils::getFullPath(dllPath);
    
    std::cout << "Параметры:\n";
    std::cout << "  Процесс: " << argv[1 + argOffset] << "\n";
    std::cout << "  DLL: " << dllPath.begin() << std::endl;
    std::cout << "  Ожидание: " << (waitForProcess ? "да" : "нет") << "\n";
    std::cout << "\n";
    
    // Проверяем существование DLL
    if (!Utils::fileExists(dllPath)) {
        std::cerr << "Ошибка: DLL файл не найден\n";
        std::cerr << "Путь: " << dllPath.begin() << std::endl;
        return 1;
    }
    
    // Создаём инжектор
    DLLInjector injector;
    
    InjectResult result;
    
    if (waitForProcess) {
        std::cout << "Ожидание запуска процесса...\n";
        result = injector.injectByName(processName, dllPath);
    } else {
        // Проверяем, запущен ли процесс
        DWORD processId = DLLInjector::getProcessIdByName(processName);
        
        if (processId == 0) {
            std::cerr << "Ошибка: процесс '" << argv[1 + argOffset] << "' не найден\n";
            std::cerr << "Используйте --wait для ожидания запуска процесса\n";
            return 1;
        }
        
        std::cout << "Процесс найден, PID: " << processId << "\n\n";
        
        result = injector.inject(processId, dllPath);
    }
    
    // Вывод результата
    std::cout << "\n";
    if (result.isSuccess()) {
        std::cout << "╔════════════════════════════════════════════════════════╗\n";
        std::cout << "║              ИНЖЕКТ УСПЕШНО ЗАВЕРШЁН!                  ║\n";
        std::cout << "╚════════════════════════════════════════════════════════╝\n";
        std::cout << "\n";
        std::cout << "Модуль загружен по адресу: " << result.remoteModule << "\n";
    } else {
        std::cout << "╔════════════════════════════════════════════════════════╗\n";
        std::cout << "║                 ОШИБКА ИНЖЕКТА                         ║\n";
        std::cout << "╚════════════════════════════════════════════════════════╝\n";
        std::cout << "\n";
        std::cout << "Код ошибки: " << result.errorCode << "\n";
        std::cout << "Сообщение: " << result.errorMessage << "\n";
        return 1;
    }
    
    return 0;
}
