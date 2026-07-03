#pragma once

#include <vector>
#include "TextureAtlas.h"

class ParticleSystem {
public:
    struct Particle {
        Vec2 position{0.0f, 0.0f};
        Vec2 velocity{0.0f, 0.0f};
        Vec2 acceleration{0.0f, 0.0f};
        Color color{1.0f, 1.0f, 1.0f, 1.0f};
        float rotation = 0.0f;
        float rotationSpeed = 0.0f;
        float scale = 1.0f;
        float lifetime = 1.0f;
        float age = 0.0f;
        bool active = false;
    };

    ParticleSystem();

    void init(int maxParticles = 500);
    void emitDust(const Vec2& position, const Color& color, int count);
    void emitFeathers(const Vec2& position, int count);
    void emitCoinGlow(const Vec2& position, int count);
    void update(float dt);
    void render(SpriteBatch& batch);
    void clear();

    std::vector<Particle>& particles() { return particles_; }

private:
    std::vector<Particle> particles_;
    int poolIndex_ = 0;

    Particle* acquireParticle();
};

class ObjectPool {
public:
    template<typename T>
    static ObjectPool& instance() {
        static ObjectPool pool;
        return pool;
    }

    template<typename T>
    T* acquire() {
        auto& pool = getPool<T>();
        if (!pool.available.empty()) {
            T* obj = pool.available.back();
            pool.available.pop_back();
            new (obj) T();
            return obj;
        }
        return nullptr;
    }

    template<typename T>
    void release(T* obj) {
        auto& pool = getPool<T>();
        obj->~T();
        pool.available.push_back(obj);
    }

private:
    ObjectPool() = default;
    std::vector<void*> available_;

    template<typename T>
    struct PoolInfo {
        std::vector<T*> available;
    };

    template<typename T>
    PoolInfo<T>& getPool() {
        static PoolInfo<T> pool;
        return pool;
    }
};