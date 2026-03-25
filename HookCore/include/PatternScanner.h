#pragma once

#include <windows.h>
#include <string>
#include <vector>
#include <optional>

namespace HookCore {

// Результаты сканирования
enum class ScanResult {
    Success,
    ModuleNotFound,
    PatternNotFound,
    InvalidPattern
};

// Структура найденного адреса
struct FoundAddress {
    void* address = nullptr;
    bool valid() const { return address != nullptr; }
};

// Pattern Scanner - поиск по сигнатурам
class PatternScanner {
public:
    static PatternScanner& getInstance();
    
    // Получить базовый адрес модуля
    static uintptr_t getModuleBase(const std::wstring& moduleName);
    static size_t getModuleSize(const std::wstring& moduleName);
    
    // Поиск по паттерну с маской
    // pattern: "48 8B ?? ?? ?? 89" где ?? - любые байты
    FoundAddress findPattern(const std::wstring& moduleName, const char* pattern);
    
    // Поиск всех вхождений
    std::vector<void*> findAll(const std::wstring& moduleName, const char* pattern);
    
    // Парсинг строки паттерна
    static std::optional<std::vector<std::pair<uint8_t, uint8_t>>> parsePattern(const char* pattern);
    
    // Последнее состояние
    ScanResult getLastResult() const { return lastResult_; }
    std::string getLastError() const { return lastError_; }

private:
    PatternScanner() = default;
    
    ScanResult lastResult_ = ScanResult::Success;
    std::string lastError_;
    
    // Внутреннее сканирование
    void* scanRange(uintptr_t start, size_t size, const std::vector<std::pair<uint8_t, uint8_t>>& pattern);
};

// Вспомогательные функции для сигнатур
namespace Signatures {

// Создание паттерна из строки
std::vector<std::pair<uint8_t, uint8_t>> createPattern(const std::string& hex);

// Проверка соответствия байтов
bool matchBytes(const uint8_t* data, const std::vector<std::pair<uint8_t, uint8_t>>& pattern);

} // namespace Signatures

} // namespace HookCore
