#include "PatternScanner.h"
#include <Psapi.h>
#include <iostream>

#pragma comment(lib, "psapi.lib")

namespace HookCore {

PatternScanner& PatternScanner::getInstance() {
    static PatternScanner instance;
    return instance;
}

uintptr_t PatternScanner::getModuleBase(const std::wstring& moduleName) {
    HMODULE hModule = GetModuleHandleW(moduleName.c_str());
    if (!hModule) {
        return 0;
    }
    return reinterpret_cast<uintptr_t>(hModule);
}

size_t PatternScanner::getModuleSize(const std::wstring& moduleName) {
    HMODULE hModule = GetModuleHandleW(moduleName.c_str());
    if (!hModule) {
        return 0;
    }
    
    MODULEINFO moduleInfo = {};
    if (!GetModuleInformation(GetCurrentProcess(), hModule, &moduleInfo, sizeof(moduleInfo))) {
        return 0;
    }
    
    return moduleInfo.SizeOfImage;
}

std::optional<std::vector<std::pair<uint8_t, uint8_t>>> PatternScanner::parsePattern(const char* pattern) {
    std::vector<std::pair<uint8_t, uint8_t>> result;
    
    if (!pattern || !*pattern) {
        return std::nullopt;
    }
    
    const char* ptr = pattern;
    
    while (*ptr) {
        // Пропускаем пробелы
        while (*ptr == ' ') ptr++;
        if (!*ptr) break;
        
        // Читаем два символа
        if (!ptr[0] || !ptr[1]) {
            return std::nullopt;  // Неполный байт
        }
        
        if (ptr[0] == '?' && ptr[1] == '?') {
            // Wildcard (любой байт)
            result.emplace_back(0, 0);
            ptr += 2;
        } else {
            // Шестнадцатеричное значение
            uint8_t byte = 0;
            uint8_t mask = 0xFF;
            
            for (int i = 0; i < 2; i++) {
                char c = ptr[i];
                byte <<= 4;
                
                if (c >= '0' && c <= '9') {
                    byte |= (c - '0');
                } else if (c >= 'A' && c <= 'F') {
                    byte |= (c - 'A' + 10);
                } else if (c >= 'a' && c <= 'f') {
                    byte |= (c - 'a' + 10);
                } else if (c == '?') {
                    // Частичный wildcard (редко используется)
                    mask &= 0xF0 >> (i * 4);
                } else {
                    return std::nullopt;  // Неверный символ
                }
            }
            
            result.emplace_back(byte, mask);
            ptr += 2;
        }
    }
    
    if (result.empty()) {
        return std::nullopt;
    }
    
    return result;
}

void* PatternScanner::scanRange(uintptr_t start, size_t size, const std::vector<std::pair<uint8_t, uint8_t>>& pattern) {
    if (pattern.empty()) return nullptr;
    
    size_t patternSize = pattern.size();
    if (patternSize > size) return nullptr;
    
    const uint8_t* data = reinterpret_cast<const uint8_t*>(start);
    size_t scanEnd = size - patternSize;
    
    for (size_t i = 0; i <= scanEnd; i++) {
        bool found = true;
        
        for (size_t j = 0; j < patternSize; j++) {
            uint8_t patternByte = pattern[j].first;
            uint8_t patternMask = pattern[j].second;
            uint8_t dataByte = data[i + j];
            
            // Проверяем байт с маской
            if ((dataByte & patternMask) != (patternByte & patternMask)) {
                found = false;
                break;
            }
        }
        
        if (found) {
            return const_cast<void*>(reinterpret_cast<const void*>(&data[i]));
        }
    }
    
    return nullptr;
}

FoundAddress PatternScanner::findPattern(const std::wstring& moduleName, const char* pattern) {
    FoundAddress result;
    
    // Парсим паттерн
    auto parsedPattern = parsePattern(pattern);
    if (!parsedPattern) {
        lastResult_ = ScanResult::InvalidPattern;
        lastError_ = "Неверный формат паттерна: " + std::string(pattern);
        return result;
    }
    
    // Получаем модуль
    uintptr_t moduleBase = getModuleBase(moduleName);
    if (!moduleBase) {
        lastResult_ = ScanResult::ModuleNotFound;
        lastError_ = "Модуль не найден: " + std::string(moduleName.begin(), moduleName.end());
        return result;
    }
    
    size_t moduleSize = getModuleSize(moduleName);
    if (!moduleSize) {
        lastResult_ = ScanResult::ModuleNotFound;
        lastError_ = "Не удалось получить размер модуля";
        return result;
    }
    
    // Сканируем
    void* address = scanRange(moduleBase, moduleSize, *parsedPattern);
    
    if (!address) {
        lastResult_ = ScanResult::PatternNotFound;
        lastError_ = "Паттерн не найден в модуле";
        return result;
    }
    
    result.address = address;
    lastResult_ = ScanResult::Success;
    return result;
}

std::vector<void*> PatternScanner::findAll(const std::wstring& moduleName, const char* pattern) {
    std::vector<void*> results;
    
    auto parsedPattern = parsePattern(pattern);
    if (!parsedPattern) {
        return results;
    }
    
    uintptr_t moduleBase = getModuleBase(moduleName);
    if (!moduleBase) {
        return results;
    }
    
    size_t moduleSize = getModuleSize(moduleName);
    if (!moduleSize) {
        return results;
    }
    
    const uint8_t* data = reinterpret_cast<const uint8_t*>(moduleBase);
    size_t patternSize = parsedPattern->size();
    size_t scanEnd = moduleSize - patternSize;
    
    for (size_t i = 0; i <= scanEnd; i++) {
        bool found = true;
        
        for (size_t j = 0; j < patternSize; j++) {
            uint8_t patternByte = (*parsedPattern)[j].first;
            uint8_t patternMask = (*parsedPattern)[j].second;
            uint8_t dataByte = data[i + j];
            
            if ((dataByte & patternMask) != (patternByte & patternMask)) {
                found = false;
                break;
            }
        }
        
        if (found) {
            results.push_back(const_cast<void*>(reinterpret_cast<const void*>(&data[i])));
            // Пропускаем найденное совпадение для поиска следующего
            i += patternSize - 1;
        }
    }
    
    return results;
}

// Вспомогательные функции
namespace Signatures {

std::vector<std::pair<uint8_t, uint8_t>> createPattern(const std::string& hex) {
    auto result = PatternScanner::parsePattern(hex.c_str());
    if (result) {
        return *result;
    }
    return {};
}

bool matchBytes(const uint8_t* data, const std::vector<std::pair<uint8_t, uint8_t>>& pattern) {
    if (!data || pattern.empty()) return false;
    
    for (size_t i = 0; i < pattern.size(); i++) {
        uint8_t patternByte = pattern[i].first;
        uint8_t patternMask = pattern[i].second;
        uint8_t dataByte = data[i];
        
        if ((dataByte & patternMask) != (patternByte & patternMask)) {
            return false;
        }
    }
    
    return true;
}

} // namespace Signatures

} // namespace HookCore
