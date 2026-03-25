#include "MemoryProtection.h"
#include <iostream>
#include <vector>

namespace HookCore {

// ==================== MemoryProtection ====================

MemoryProtection::~MemoryProtection() {
    if (isValid_ && !restored_) {
        restoreProtection();
    }
}

bool MemoryProtection::changeProtection(void* address, size_t size, DWORD newProtection) {
    if (!address || size == 0) {
        return false;
    }
    
    address_ = address;
    size_ = size;
    
    BOOL result = VirtualProtect(address, size, newProtection, &oldProtection_);
    
    if (!result) {
        DWORD error = GetLastError();
        std::cerr << "[MemoryProtection] Ошибка VirtualProtect: " << error << std::endl;
        return false;
    }
    
    isValid_ = true;
    restored_ = false;
    return true;
}

bool MemoryProtection::restoreProtection() {
    if (!isValid_ || restored_) {
        return false;
    }
    
    DWORD dummy;
    BOOL result = VirtualProtect(address_, size_, oldProtection_, &dummy);
    
    if (!result) {
        DWORD error = GetLastError();
        std::cerr << "[MemoryProtection] Ошибка восстановления защиты: " << error << std::endl;
        return false;
    }
    
    restored_ = true;
    isValid_ = false;
    return true;
}

// ==================== ScopedMemoryWrite ====================

ScopedMemoryWrite::ScopedMemoryWrite(void* address, size_t size)
    : address_(address), size_(size) {
    // Изменяем защиту на PAGE_EXECUTE_READWRITE
    protection_.changeProtection(address, size, PAGE_EXECUTE_READWRITE);
}

ScopedMemoryWrite::~ScopedMemoryWrite() {
    // Автоматическое восстановление защиты (RAII)
}

bool ScopedMemoryWrite::writeBytes(const uint8_t* data, size_t size) {
    return writeBytes(data, size, 0);
}

bool ScopedMemoryWrite::writeBytes(const uint8_t* data, size_t size, size_t offset) {
    if (!protection_.isValid() || !data) {
        return false;
    }
    
    if (offset + size > size_) {
        return false;  // Выход за границы
    }
    
    uint8_t* target = reinterpret_cast<uint8_t*>(address_) + offset;
    memcpy(target, data, size);
    
    // Синхронизация кэша инструкций (важно для x64)
    FlushInstructionCache(GetCurrentProcess(), target, size);
    
    return true;
}

// ==================== Memory Utilities ====================

namespace Memory {

bool writeBytes(void* address, const uint8_t* data, size_t size) {
    ScopedMemoryWrite writer(address, size);
    return writer.isValid() && writer.writeBytes(data, size);
}

bool readBytes(void* address, uint8_t* buffer, size_t size) {
    if (!address || !buffer || size == 0) {
        return false;
    }
    
    // Чтение обычно не требует изменения защиты
    memcpy(buffer, address, size);
    return true;
}

bool fillNop(void* address, size_t size) {
    std::vector<uint8_t> nops(size, 0x90);  // 0x90 = NOP
    return writeBytes(address, nops.data(), size);
}

} // namespace Memory

} // namespace HookCore
