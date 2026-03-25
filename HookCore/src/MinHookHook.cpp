#include "MinHookHook.h"
#include <iostream>

namespace HookCore {

MinHookWrapper& MinHookWrapper::getInstance() {
    static MinHookWrapper instance;
    return instance;
}

bool MinHookWrapper::initialize() {
    if (initialized_) {
        return true;
    }
    
    std::cout << "[MinHook] Попытка инициализации..." << std::endl;
    
    // Здесь должен быть вызов MH_Initialize()
    // Для демонстрации - заглушка
    
    // #ifdef USE_MINHOOK
    // MH_STATUS status = MH_Initialize();
    // if (status == MH_OK) {
    //     initialized_ = true;
    //     std::cout << "[MinHook] Инициализация успешна" << std::endl;
    // } else {
    //     std::cerr << "[MinHook] Ошибка инициализации: " << status << std::endl;
    // }
    // #else
    
    std::cout << "[MinHook] MinHook не подключён (демонстрационный режим)" << std::endl;
    std::cout << "[MinHook] Для использования подключите библиотеку MinHook" << std::endl;
    
    // #endif
    
    initialized_ = false;  // В демонстрационном режиме
    return initialized_;
}

void MinHookWrapper::shutdown() {
    if (!initialized_) {
        return;
    }
    
    // Здесь должен быть вызов MH_Uninitialize()
    
    initialized_ = false;
    status_ = MinHookStatus::NotInitialized;
    
    std::cout << "[MinHook] Завершение работы" << std::endl;
}

bool MinHookWrapper::enableHook(void* target) {
    if (!initialized_) {
        return false;
    }
    
    // Здесь должен быть вызов MH_EnableHook(target)
    
    status_ = MinHookStatus::HookEnabled;
    std::cout << "[MinHook] Хук включён: " << target << std::endl;
    
    return true;
}

bool MinHookWrapper::disableHook(void* target) {
    if (!initialized_) {
        return false;
    }
    
    // Здесь должен быть вызов MH_DisableHook(target)
    
    status_ = MinHookStatus::HookCreated;
    std::cout << "[MinHook] Хук выключен: " << target << std::endl;
    
    return true;
}

MinHookWrapper::ComparisonResult MinHookWrapper::compare() {
    ComparisonResult result;
    
    result.ownImplementation = true;
    result.minHookAvailable = false;  // Нужно подключить
    
    result.notes = R"(
=== Сравнение собственной реализации и MinHook ===

Собственная реализация (TrampolineHook):
✅ Полный контроль над кодом
✅ Понимание внутренних процессов
✅ Не требует внешних зависимостей
✅ Гибкая настройка под свои нужды
⚠️  Требует тщательного тестирования
⚠️  Нужно самому обрабатывать все edge cases

MinHook (библиотека):
✅ Проверенная временем библиотека
✅ Используется во многих проектах
✅ Хорошая документация
✅ Кроссплатформенность
⚠️  Внешняя зависимость
⚠️  Меньше контроля над внутренностями
⚠️  Нужно собирать отдельно

Рекомендация:
- Для обучения: своя реализация
- Для продакшена: MinHook или своя + тесты
)";
    
    return result;
}

} // namespace HookCore
