#pragma once

#include <cstdint>
#include <functional>
#include <vector>
#include "MathTypes.h"

namespace ECS {

using Entity = uint32_t;
using ComponentType = uint8_t;

constexpr Entity INVALID_ENTITY = 0xFFFFFFFF;

class EntityManager {
public:
    EntityManager() : nextEntityId_(1) {}

    Entity createEntity() {
        if (!availableEntities_.empty()) {
            Entity id = availableEntities_.back();
            availableEntities_.pop_back();
            return id;
        }
        return nextEntityId_++;
    }

    void destroyEntity(Entity entity) {
        if (entity != INVALID_ENTITY) {
            availableEntities_.push_back(entity);
        }
    }

private:
    Entity nextEntityId_;
    std::vector<Entity> availableEntities_;
};

struct Transform {
    Vec2 position{0.0f, 0.0f};
    Vec2 scale{1.0f, 1.0f};
    float rotation = 0.0f;
};

struct SpriteComponent {
    int atlasId = 0;
    int frameId = 0;
    Vec2 frameSize{0.72f, 0.56f};
    Color tint{1.0f, 1.0f, 1.0f, 1.0f};
};

struct AnimationComponent {
    int currentFrame = 0;
    int frameCount = 1;
    float frameDuration = 0.1f;
    float elapsedTime = 0.0f;
    bool playing = true;
    bool loop = true;
};

struct PhysicsComponent {
    Vec2 velocity{0.0f, 0.0f};
    bool gravity = true;
    bool collides = true;
};

struct RenderOrderComponent {
    int order = 0;
};

struct LifetimeComponent {
    float lifetime = 1.0f;
    float age = 0.0f;
};

struct ParticleComponent {
    Vec2 direction{0.0f, 0.0f};
    Vec2 spread{0.5f, 0.5f};
    float speed = 1.0f;
    float gravity = 0.0f;
};

struct TweenComponent {
    float startValue = 0.0f;
    float endValue = 1.0f;
    float duration = 1.0f;
    float elapsed = 0.0f;
    int easingType = 0;
    bool active = false;
    std::function<void(float)> onUpdate;
    std::function<void()> onComplete;
};

struct PlayerStatsComponent {
    int gamesPlayed = 0;
    int totalPipesPassed = 0;
    int totalCoins = 0;
    int highestRank = 0;
    int totalScore = 0;
    long playTimeSeconds = 0;
};

struct CoinComponent {
    bool collected = false;
    float rotation = 0.0f;
    float bobPhase = 0.0f;
};

struct ShopItemComponent {
    int itemId = 0;
    int price = 0;
    bool unlocked = false;
};

} // namespace ECS