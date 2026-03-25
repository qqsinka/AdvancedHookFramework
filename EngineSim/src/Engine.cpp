#include "Engine.h"
#include <iostream>
#include <chrono>
#include <thread>

namespace Engine {

// ==================== GameEngine ====================

GameEngine& GameEngine::getInstance() {
    static GameEngine instance;
    return instance;
}

bool GameEngine::initialize(int width, int height, const std::string& title) {
    width_ = width;
    height_ = height;
    title_ = title;
    
    std::cout << "[Engine] Инициализация движка..." << std::endl;
    std::cout << "[Engine] Размер окна: " << width << "x" << height << std::endl;
    std::cout << "[Engine] Заголовок: " << title << std::endl;
    
    // Создаём тестовые сущности
    auto& em = EntityManager::getInstance();
    
    // Игрок
    Entity* player = em.createEntity();
    player->addComponent<TransformComponent>();
    player->addComponent<HealthComponent>();
    auto* playerMove = player->addComponent<MovementComponent>();
    playerMove->speed = 8.0f;
    
    // Враг 1
    Entity* enemy1 = em.createEntity();
    enemy1->addComponent<TransformComponent>();
    enemy1->addComponent<HealthComponent>();
    enemy1->addComponent<MovementComponent>();
    
    // Враг 2
    Entity* enemy2 = em.createEntity();
    enemy2->addComponent<TransformComponent>();
    enemy2->addComponent<HealthComponent>();
    enemy2->addComponent<MovementComponent>();
    
    std::cout << "[Engine] Создано сущностей: " << em.getAllEntities().size() << std::endl;
    
    running_ = true;
    return true;
}

void GameEngine::shutdown() {
    std::cout << "[Engine] Завершение работы..." << std::endl;
    running_ = false;
}

void GameEngine::run() {
    std::cout << "[Engine] Запуск игрового цикла..." << std::endl;
    
    auto lastTime = std::chrono::high_resolution_clock::now();
    
    while (running_) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;
        
        // Ограничение FPS (для стабильности)
        if (deltaTime > 0.1f) deltaTime = 0.1f;
        
        // Обновление статистики
        stats_.deltaTime = deltaTime;
        stats_.totalTime += deltaTime;
        fpsFrames_++;
        fpsTime_ += deltaTime;
        
        if (fpsTime_ >= 1.0f) {
            stats_.fps = static_cast<float>(fpsFrames_) / fpsTime_;
            stats_.frameCount = fpsFrames_;
            fpsFrames_ = 0;
            fpsTime_ = 0.0f;
        }
        
        // === GAME LOOP ===
        processInput();
        update(deltaTime);
        physicsUpdate(deltaTime);
        render();
        
        // Небольшая задержка для стабильности
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

// ==================== ФАЗЫ GAME LOOP ====================

void GameEngine::processInput() {
    // Обработка ввода (упрощённо)
    // В реальной игре здесь был бы опрос клавиатуры/мыши
}

void GameEngine::update(float deltaTime) {
    // Обновление логики игры
    updateEntities(deltaTime);
    
    // Вызов callback'ов
    for (auto& callback : frameCallbacks_) {
        callback();
    }
}

void GameEngine::physicsUpdate(float deltaTime) {
    // Физические расчёты
    auto& em = EntityManager::getInstance();
    auto entities = em.getEntitiesWithComponent(ComponentType::Movement);
    
    for (auto* entity : entities) {
        auto* transform = entity->getComponent<TransformComponent>();
        auto* movement = entity->getComponent<MovementComponent>();
        
        if (transform && movement) {
            // Применяем движение
            transform->move(
                movement->velocityX * deltaTime,
                movement->velocityY * deltaTime,
                movement->velocityZ * deltaTime
            );
        }
    }
}

void GameEngine::render() {
    // Отрисовка кадра
    renderFrame();
}

// ==================== СКРЫТЫЕ ФУНКЦИИ (для хуков) ====================

void GameEngine::updateEntities(float deltaTime) {
    auto& em = EntityManager::getInstance();
    
    for (auto* entity : em.getAllEntities()) {
        if (entity && entity->isActive()) {
            entity->update(deltaTime);
        }
    }
}

bool GameEngine::applyDamage(Entity* entity, float amount) {
    if (!entity) return false;
    
    auto* health = entity->getComponent<HealthComponent>();
    if (!health) return false;
    
    bool died = health->takeDamage(amount);
    
    if (died) {
        std::cout << "[Engine] Сущность #" << entity->getID() << " умерла" << std::endl;
        entity->setActive(false);
    } else {
        std::cout << "[Engine] Сущность #" << entity->getID() 
                  << " получила урон: " << amount 
                  << " (HP: " << health->currentHealth << "/" << health->maxHealth << ")" 
                  << std::endl;
    }
    
    return died;
}

void GameEngine::renderFrame() {
    // Симуляция рендера
    // В реальной игре здесь был бы DirectX/OpenGL/Vulkan
    
    auto& em = EntityManager::getInstance();
    
    std::cout << "\n=== RENDER FRAME " << stats_.frameCount << " ===" << std::endl;
    
    for (auto* entity : em.getAllEntities()) {
        if (entity && entity->isActive()) {
            auto* transform = entity->getComponent<TransformComponent>();
            auto* health = entity->getComponent<HealthComponent>();
            
            if (transform) {
                std::cout << "Entity #" << entity->getID() 
                          << " Pos: (" << transform->x << ", " 
                                   << transform->y << ", " 
                                   << transform->z << ")"
                          << " HP: " << (health ? health->currentHealth : 0)
                          << std::endl;
            }
        }
    }
}

// ==================== Глобальные функции для хуков ====================

namespace Functions {

// Обёртки для pattern scanning
void UpdateEntities(float deltaTime) {
    GameEngine::getInstance().updateEntities(deltaTime);
}

bool ApplyDamage(Entity* entity, float amount) {
    return GameEngine::getInstance().applyDamage(entity, amount);
}

void RenderFrame() {
    GameEngine::getInstance().renderFrame();
}

} // namespace Functions

} // namespace Engine

// ==================== main ====================

int main() {
    std::cout << "╔════════════════════════════════════════╗" << std::endl;
    std::cout << "║   EngineSim v1.0 - Mini Game Engine    ║" << std::endl;
    std::cout << "║   Для тестирования Hook Framework       ║" << std::endl;
    std::cout << "╚════════════════════════════════════════╝" << std::endl;
    std::cout << std::endl;
    
    auto& engine = Engine::GameEngine::getInstance();
    
    if (!engine.initialize(800, 600, "EngineSim - Hook Test")) {
        std::cerr << "[Error] Не удалось инициализировать движок" << std::endl;
        return 1;
    }
    
    engine.run();
    
    return 0;
}
