#include "Injector.h"
#include <TlHelp32.h>
#include <iostream>

#pragma comment(lib, "tlhelp32.lib")

namespace Injector {

// ==================== DLLInjector ====================

InjectResult DLLInjector::inject(DWORD processId, const std::wstring& dllPath) {
    return injectInternal(processId, dllPath);
}

InjectResult DLLInjector::injectByName(const std::wstring& processName, const std::wstring& dllPath) {
    Utils::log("Поиск процесса: " + std::string(processName.begin(), processName.end()));
    
    DWORD processId = waitForProcess(processName, 30000);
    
    if (processId == 0) {
        InjectResult result;
        result.errorMessage = "Процесс не найден: " + std::string(processName.begin(), processName.end());
        lastError_ = result.errorMessage;
        return result;
    }
    
    Utils::log("Процесс найден, PID: " + std::to_string(processId));
    
    return injectInternal(processId, dllPath);
}

InjectResult DLLInjector::injectInternal(DWORD processId, const std::wstring& dllPath) {
    InjectResult result;
    
    Utils::log("Начало инжекта в процесс " + std::to_string(processId));
    
    // Проверяем существование DLL
    if (!Utils::fileExists(dllPath)) {
        result.errorMessage = "DLL файл не найден: " + std::string(dllPath.begin(), dllPath.end());
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    // Открываем процесс
    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    
    if (!hProcess) {
        result.errorCode = GetLastError();
        result.errorMessage = "Не удалось открыть процесс. Ошибка: " + std::to_string(result.errorCode);
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    Utils::log("Процесс открыт, хендл: " + std::to_string(reinterpret_cast<uintptr_t>(hProcess)));
    
    // Выделяем память в удалённом процессе
    size_t dllPathSize = (dllPath.length() + 1) * sizeof(wchar_t);
    void* remoteMemory = VirtualAllocEx(hProcess, nullptr, dllPathSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    
    if (!remoteMemory) {
        result.errorCode = GetLastError();
        result.errorMessage = "Не удалось выделить память. Ошибка: " + std::to_string(result.errorCode);
        CloseHandle(hProcess);
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    Utils::log("Память выделена: " + std::to_string(reinterpret_cast<uintptr_t>(remoteMemory)));
    
    // Записываем путь к DLL в удалённый процесс
    if (!WriteProcessMemory(hProcess, remoteMemory, dllPath.c_str(), dllPathSize, nullptr)) {
        result.errorCode = GetLastError();
        result.errorMessage = "Не удалось записать память. Ошибка: " + std::to_string(result.errorCode);
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    Utils::log("Путь к DLL записан в удалённый процесс");
    
    // Получаем адрес LoadLibraryW
    HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");
    if (!hKernel32) {
        result.errorCode = GetLastError();
        result.errorMessage = "Не удалось получить kernel32.dll";
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    FARPROC loadLibraryAddr = GetProcAddress(hKernel32, "LoadLibraryW");
    if (!loadLibraryAddr) {
        result.errorCode = GetLastError();
        result.errorMessage = "Не удалось получить адрес LoadLibraryW";
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    Utils::log("Адрес LoadLibraryW: " + std::to_string(reinterpret_cast<uintptr_t>(loadLibraryAddr)));
    
    // Создаём удалённый поток для загрузки DLL
    HANDLE hThread = CreateRemoteThread(
        hProcess,
        nullptr,
        0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(loadLibraryAddr),
        remoteMemory,
        0,
        nullptr
    );
    
    if (!hThread) {
        result.errorCode = GetLastError();
        result.errorMessage = "Не удалось создать удалённый поток. Ошибка: " + std::to_string(result.errorCode);
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    Utils::log("Удалённый поток создан, ожидаем завершения...");
    
    // Ожидаем завершения потока
    WaitForSingleObject(hThread, INFINITE);
    
    // Получаем хендл загруженного модуля
    DWORD exitCode;
    GetExitCodeThread(hThread, &exitCode);
    result.remoteModule = reinterpret_cast<HMODULE>(exitCode);
    
    Utils::log("DLL загружен, хендл модуля: " + std::to_string(reinterpret_cast<uintptr_t>(result.remoteModule)));
    
    // Освобождаем ресурсы
    VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
    CloseHandle(hThread);
    CloseHandle(hProcess);
    
    if (!result.remoteModule) {
        result.errorMessage = "LoadLibraryW вернула null";
        lastError_ = result.errorMessage;
        Utils::logError(result.errorMessage);
        return result;
    }
    
    result.success = true;
    Utils::log("Инжект успешно завершён!");
    
    return result;
}

bool DLLInjector::eject(DWORD processId, HMODULE module) {
    Utils::log("Выгрузка DLL из процесса " + std::to_string(processId));
    
    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    
    if (!hProcess) {
        lastError_ = "Не удалось открыть процесс";
        return false;
    }
    
    // Получаем адрес FreeLibrary
    HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");
    FARPROC freeLibraryAddr = GetProcAddress(hKernel32, "FreeLibrary");
    
    if (!freeLibraryAddr) {
        CloseHandle(hProcess);
        lastError_ = "Не удалось получить адрес FreeLibrary";
        return false;
    }
    
    // Создаём удалённый поток для выгрузки
    HANDLE hThread = CreateRemoteThread(
        hProcess,
        nullptr,
        0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(freeLibraryAddr),
        module,
        0,
        nullptr
    );
    
    if (!hThread) {
        CloseHandle(hProcess);
        lastError_ = "Не удалось создать удалённый поток";
        return false;
    }
    
    WaitForSingleObject(hThread, INFINITE);
    
    CloseHandle(hThread);
    CloseHandle(hProcess);
    
    Utils::log("DLL выгружен");
    
    return true;
}

bool DLLInjector::isProcessRunning(const std::wstring& processName) {
    return getProcessIdByName(processName) != 0;
}

DWORD DLLInjector::getProcessIdByName(const std::wstring& processName) {
    DWORD processId = 0;
    
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return 0;
    }
    
    PROCESSENTRY32W processEntry = {};
    processEntry.dwSize = sizeof(PROCESSENTRY32W);
    
    if (Process32FirstW(hSnapshot, &processEntry)) {
        do {
            if (processName == processEntry.szExeFile) {
                processId = processEntry.th32ProcessID;
                break;
            }
        } while (Process32NextW(hSnapshot, &processEntry));
    }
    
    CloseHandle(hSnapshot);
    
    return processId;
}

std::vector<DWORD> DLLInjector::getAllProcessIdsByName(const std::wstring& processName) {
    std::vector<DWORD> processIds;
    
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return processIds;
    }
    
    PROCESSENTRY32W processEntry = {};
    processEntry.dwSize = sizeof(PROCESSENTRY32W);
    
    if (Process32FirstW(hSnapshot, &processEntry)) {
        do {
            if (processName == processEntry.szExeFile) {
                processIds.push_back(processEntry.th32ProcessID);
            }
        } while (Process32NextW(hSnapshot, &processEntry));
    }
    
    CloseHandle(hSnapshot);
    
    return processIds;
}

DWORD DLLInjector::waitForProcess(const std::wstring& processName, DWORD timeoutMs) {
    Utils::log("Ожидание процесса: " + std::string(processName.begin(), processName.end()));
    Utils::log("Таймаут: " + std::to_string(timeoutMs) + " мс");
    
    DWORD startTime = GetTickCount();
    
    while (GetTickCount() - startTime < timeoutMs) {
        DWORD processId = getProcessIdByName(processName);
        
        if (processId != 0) {
            Utils::log("Процесс найден через " + std::to_string(GetTickCount() - startTime) + " мс");
            return processId;
        }
        
        Sleep(500);  // Ждём 500 мс перед следующей проверкой
    }
    
    Utils::log("Процесс не найден за время ожидания");
    return 0;
}

// ==================== Utils ====================

namespace Utils {

std::wstring getFullPath(const std::wstring& dllPath) {
    wchar_t fullPath[MAX_PATH];
    GetFullPathNameW(dllPath.c_str(), MAX_PATH, fullPath, nullptr);
    return fullPath;
}

bool fileExists(const std::wstring& path) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES;
}

bool isProcess64Bit(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, processId);
    
    if (!hProcess) {
        return false;
    }
    
    BOOL isWow64 = FALSE;
    IsWow64Process(hProcess, &isWow64);
    
    CloseHandle(hProcess);
    
    // Если процесс WOW64 - значит 32-битный
    // Если не WOW64 - нужно проверить архитектуру системы
    if (isWow64) {
        return false;
    }
    
    // Для простоты считаем, что если не WOW64, то 64-битный
    // В реальности нужно использовать IsNativeProcess
    return true;
}

void log(const std::string& message) {
    std::cout << "[Injector] " << message << std::endl;
}

void logError(const std::string& message) {
    std::cerr << "[Injector] ERROR: " << message << std::endl;
}

} // namespace Utils

} // namespace Injector
