#pragma once

#include <windows.h>
#include <cstdint>

namespace HookCore {

// Класс для безопасной работы с защитой памяти
class MemoryProtection {
public:
    MemoryProtection() = default;
    ~MemoryProtection();
    
    // Изменить защиту страницы
    bool changeProtection(void* address, size_t size, DWORD newProtection);
    
    // Восстановить оригинальную защиту
    bool restoreProtection();
    
    // Проверка успешности
    bool isValid() const { return isValid_; }
    
    // RAII: автоматическое восстановление при выходе из скоупа
    // Используйте через scoped_write или scoped_execute

private:
    void* address_ = nullptr;
    size_t size_ = 0;
    DWORD oldProtection_ = 0;
    bool isValid_ = false;
    bool restored_ = false;
};

// RAII обёртка для записи в память
class ScopedMemoryWrite {
public:
    ScopedMemoryWrite(void* address, size_t size);
    ~ScopedMemoryWrite();
    
    bool isValid() const { return protection_.isValid(); }
    void* getAddress() const { return address_; }
    
    // Записать байты
    bool writeBytes(const uint8_t* data, size_t size);
    bool writeBytes(const uint8_t* data, size_t size, size_t offset);
    
    // Записать значение
    template<typename T>
    bool writeValue(const T& value, size_t offset = 0) {
        return writeBytes(reinterpret_cast<const uint8_t*>(&value), sizeof(T), offset);
    }

private:
    void* address_ = nullptr;
    size_t size_ = 0;
    MemoryProtection protection_;
};

// Утилиты
namespace Memory {

// Безопасная запись байтов
bool writeBytes(void* address, const uint8_t* data, size_t size);

// Безопасная запись значения
template<typename T>
bool writeValue(void* address, const T& value) {
    return writeBytes(address, reinterpret_cast<const uint8_t*>(&value), sizeof(T));
}

// Прочитать байты
bool readBytes(void* address, uint8_t* buffer, size_t size);

// NOP-заполнение
bool fillNop(void* address, size_t size);

} // namespace Memory

} // namespace HookCore
