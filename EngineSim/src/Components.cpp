#include "Components.h"
#include <cmath>

namespace Engine {

// ==================== TransformComponent ====================

void TransformComponent::update(float deltaTime) {
    // Базовое обновление (может быть расширено)
    (void)deltaTime;
}

void TransformComponent::setPosition(float newX, float newY, float newZ) {
    x = newX;
    y = newY;
    z = newZ;
}

void TransformComponent::move(float dx, float dy, float dz) {
    x += dx;
    y += dy;
    z += dz;
}

// ==================== HealthComponent ====================

void HealthComponent::update(float deltaTime) {
    // Регенерация (если нужна)
    (void)deltaTime;
}

bool HealthComponent::takeDamage(float amount) {
    if (isInvincible) {
        return false;  // God mode активен
    }
    
    currentHealth -= amount;
    if (currentHealth <= 0) {
        currentHealth = 0;
        return true;  // Сущность умерла
    }
    return false;
}

void HealthComponent::heal(float amount) {
    currentHealth += amount;
    if (currentHealth > maxHealth) {
        currentHealth = maxHealth;
    }
}

bool HealthComponent::isAlive() const {
    return currentHealth > 0;
}

// ==================== MovementComponent ====================

void MovementComponent::update(float deltaTime) {
    // Применяем скорость с множителем (для speed hack)
    float effectiveSpeed = speed * speedMultiplier;
    
    // Применяем трение
    velocityX *= friction;
    velocityY *= friction;
    velocityZ *= friction;
    
    // Останавливаем очень маленькие скорости
    const float epsilon = 0.01f;
    if (std::abs(velocityX) < epsilon) velocityX = 0.0f;
    if (std::abs(velocityY) < epsilon) velocityY = 0.0f;
    if (std::abs(velocityZ) < epsilon) velocityZ = 0.0f;
}

void MovementComponent::applyForce(float fx, float fy, float fz) {
    velocityX += fx * acceleration;
    velocityY += fy * acceleration;
    velocityZ += fz * acceleration;
}

void MovementComponent::setVelocity(float vx, float vy, float vz) {
    velocityX = vx;
    velocityY = vy;
    velocityZ = vz;
}

} // namespace Engine
