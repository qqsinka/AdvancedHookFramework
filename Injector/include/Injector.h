#pragma once

#include <windows.h>
#include <string>
#include <vector>

namespace Injector {

// Результат инжекта
struct InjectResult {
    bool success = false;
    DWORD errorCode = 0;
    std::string errorMessage;
    HMODULE remoteModule = nullptr;
    
    bool isSuccess() const { return success; }
};

// Класс для инжекта DLL
class DLLInjector {
public:
    DLLInjector() = default;
    ~DLLInjector() = default;
    
    // Инжект DLL в процесс по PID
    InjectResult inject(DWORD processId, const std::wstring& dllPath);
    
    // Инжект DLL в процесс по имени
    InjectResult injectByName(const std::wstring& processName, const std::wstring& dllPath);
    
    // Выгрузить DLL из процесса
    bool eject(DWORD processId, HMODULE module);
    
    // Проверка: запущен ли процесс
    static bool isProcessRunning(const std::wstring& processName);
    
    // Получить PID процесса по имени
    static DWORD getProcessIdByName(const std::wstring& processName);
    
    // Получить все PID процессов по имени
    static std::vector<DWORD> getAllProcessIdsByName(const std::wstring& processName);
    
    // Ожидание запуска процесса (с таймаутом)
    static DWORD waitForProcess(const std::wstring& processName, DWORD timeoutMs = 30000);
    
    // Последняя ошибка
    std::string getLastError() const { return lastError_; }

private:
    std::string lastError_;
    
    // Внутренний инжект
    InjectResult injectInternal(DWORD processId, const std::wstring& dllPath);
};

// Утилиты
namespace Utils {

// Получить полный путь к DLL
std::wstring getFullPath(const std::wstring& dllPath);

// Проверка: существует ли файл
bool fileExists(const std::wstring& path);

// Проверка: 64-битный ли процесс
bool isProcess64Bit(DWORD processId);

// Логирование
void log(const std::string& message);
void logError(const std::string& message);

} // namespace Utils

} // namespace Injector
