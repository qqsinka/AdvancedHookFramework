#pragma once

#include "Components.h"
#include <memory>
#include <vector>
#include <unordered_map>
#include <cstdint>

namespace Engine {

using EntityID = uint32_t;
constexpr EntityID INVALID_ENTITY_ID = 0xFFFFFFFF;

// Сущность - контейнер для компонентов
class Entity {
public:
    explicit Entity(EntityID id);
    ~Entity();

    EntityID getID() const { return id_; }
    bool isActive() const { return active_; }
    void setActive(bool active) { active_ = active; }

    // Добавление/получение компонентов
    template<typename T, typename... Args>
    T* addComponent(Args&&... args) {
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        T* ptr = component.get();
        components_[component->getType()] = std::move(component);
        return ptr;
    }

    template<typename T>
    T* getComponent() {
        auto it = components_.find(getComponentType<T>());
        return it != components_.end() ? static_cast<T*>(it->second.get()) : nullptr;
    }

    template<typename T>
    bool hasComponent() const {
        return components_.find(getComponentType<T>()) != components_.end();
    }

    // Обновление всех компонентов
    void update(float deltaTime);

    // EntityManager должен иметь доступ к components_
    friend class EntityManager;

private:
    template<typename T>
    static ComponentType getComponentType() {
        return T{}.getType();
    }

    EntityID id_;
    bool active_ = true;
    std::unordered_map<ComponentType, std::unique_ptr<Component>> components_;
};

// Менеджер сущностей
class EntityManager {
public:
    static EntityManager& getInstance();

    Entity* createEntity();
    Entity* getEntity(EntityID id);
    void destroyEntity(EntityID id);
    
    const std::vector<Entity*>& getAllEntities() const { return entities_; }
    
    // Поиск сущностей с определёнными компонентами
    std::vector<Entity*> getEntitiesWithComponent(ComponentType type);

private:
    std::vector<Entity*> entities_;
    EntityID nextID_ = 1;
};

} // namespace Engine
