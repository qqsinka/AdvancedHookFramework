#pragma once

#include <cstdint>
#include <string>

namespace Engine {

// Типы компонентов
enum class ComponentType : uint8_t {
    None = 0,
    Transform = 1,
    Health = 2,
    Movement = 4,
    Renderer = 8
};

// Базовый компонент
class Component {
public:
    virtual ~Component() = default;
    virtual ComponentType getType() const = 0;
    virtual void update(float deltaTime) = 0;
};

// Компонент трансформации (позиция, вращение, масштаб)
class TransformComponent : public Component {
public:
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float rotX = 0.0f, rotY = 0.0f, rotZ = 0.0f;
    float scaleX = 1.0f, scaleY = 1.0f, scaleZ = 1.0f;

    ComponentType getType() const override { return ComponentType::Transform; }
    void update(float deltaTime) override;

    void setPosition(float newX, float newY, float newZ);
    void move(float dx, float dy, float dz);
};

// Компонент здоровья
class HealthComponent : public Component {
public:
    float currentHealth = 100.0f;
    float maxHealth = 100.0f;
    bool isInvincible = false;  // Для god mode

    ComponentType getType() const override { return ComponentType::Health; }
    void update(float deltaTime) override;

    bool takeDamage(float amount);
    void heal(float amount);
    bool isAlive() const;
};

// Компонент движения
class MovementComponent : public Component {
public:
    float speed = 5.0f;
    float velocityX = 0.0f, velocityY = 0.0f, velocityZ = 0.0f;
    float acceleration = 10.0f;
    float friction = 0.9f;
    float speedMultiplier = 1.0f;  // Для speed hack

    ComponentType getType() const override { return ComponentType::Movement; }
    void update(float deltaTime) override;

    void applyForce(float fx, float fy, float fz);
    void setVelocity(float vx, float vy, float vz);
};

} // namespace Engine
