#pragma once

#include "Entity.h"
#include <functional>
#include <string>
#include <vector>

namespace Engine {

// Состояния ввода
struct InputState {
    bool keys[256] = {false};
    float mouseX = 0.0f, mouseY = 0.0f;
    bool mouseButtons[3] = {false};
};

// Статистика движка
struct EngineStats {
    uint32_t entityCount = 0;
    uint32_t frameCount = 0;
    float fps = 0.0f;
    float deltaTime = 0.0f;
    float totalTime = 0.0f;
};

// Основной класс движка
class GameEngine {
public:
    static GameEngine& getInstance();

    bool initialize(int width, int height, const std::string& title);
    void shutdown();
    void run();
    bool isRunning() const { return running_; }

    // Доступ к менеджеру сущностей
    EntityManager& getEntityManager() { return EntityManager::getInstance(); }

    // Статистика
    const EngineStats& getStats() const { return stats_; }

    // Ввод
    const InputState& getInputState() const { return input_; }

    // === ФАЗЫ GAME LOOP (для хуков) ===
    
    // 1. Обработка ввода
    void processInput();
    
    // 2. Обновление логики
    void update(float deltaTime);
    
    // 3. Физика
    void physicsUpdate(float deltaTime);
    
    // 4. Рендер
    void render();

    // === СКРЫТЫЕ ФУНКЦИИ (не экспортируются, для хуков) ===
    
    // Обновление всех сущностей
    void updateEntities(float deltaTime);
    
    // Применение урона сущности
    bool applyDamage(Entity* entity, float amount);
    
    // Отрисовка кадра (внутренняя)
    void renderFrame();

    // События
    using FrameCallback = std::function<void()>;
    void onFrameUpdate(FrameCallback callback) { frameCallbacks_.push_back(callback); }

private:
    GameEngine() = default;
    ~GameEngine() = default;

    bool running_ = false;
    int width_ = 800;
    int height_ = 600;
    std::string title_;
    
    InputState input_;
    EngineStats stats_;
    
    std::vector<FrameCallback> frameCallbacks_;
    
    // Для расчёта FPS
    float frameTime_ = 0.0f;
    uint32_t fpsFrames_ = 0;
    float fpsTime_ = 0.0f;
};

// Глобальные функции для удобства хуков
namespace Functions {
    // Эти функции будут найдены через pattern scanning
    void UpdateEntities(float deltaTime);
    bool ApplyDamage(Entity* entity, float amount);
    void RenderFrame();
}

} // namespace Engine
