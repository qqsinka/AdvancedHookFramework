#include "Entity.h"
#include <algorithm>

namespace Engine {

// ==================== Entity ====================

Entity::Entity(EntityID id) : id_(id) {}

Entity::~Entity() = default;

void Entity::update(float deltaTime) {
    if (!active_) return;
    
    for (auto& [type, component] : components_) {
        if (component) {
            component->update(deltaTime);
        }
    }
}

// ==================== EntityManager ====================

EntityManager& EntityManager::getInstance() {
    static EntityManager instance;
    return instance;
}

Entity* EntityManager::createEntity() {
    auto* entity = new Entity(nextID_++);
    entities_.push_back(entity);
    return entity;
}

Entity* EntityManager::getEntity(EntityID id) {
    for (auto* entity : entities_) {
        if (entity && entity->getID() == id) {
            return entity;
        }
    }
    return nullptr;
}

void EntityManager::destroyEntity(EntityID id) {
    auto it = std::find_if(entities_.begin(), entities_.end(),
        [id](Entity* e) { return e && e->getID() == id; });
    
    if (it != entities_.end()) {
        delete *it;
        entities_.erase(it);
    }
}

std::vector<Entity*> EntityManager::getEntitiesWithComponent(ComponentType type) {
    std::vector<Entity*> result;
    for (auto* entity : entities_) {
        if (entity && entity->isActive()) {
            // Проверяем наличие компонента
            for (const auto& [compType, comp] : entity->components_) {
                if (compType == type) {
                    result.push_back(entity);
                    break;
                }
            }
        }
    }
    return result;
}

} // namespace Engine
