#include "ParticleSystem.h"
#include "TextureAtlas.h"
#include <algorithm>
#include <random>

ParticleSystem::ParticleSystem() {}

void ParticleSystem::init(int maxParticles) {
    particles_.resize(maxParticles);
    poolIndex_ = 0;
}

ParticleSystem::Particle* ParticleSystem::acquireParticle() {
    // Find inactive particle
    for (size_t i = 0; i < particles_.size(); ++i) {
        if (!particles_[i].active) {
            particles_[i].active = true;
            particles_[i].age = 0.0f;
            return &particles_[i];
        }
    }
    return nullptr;
}

void ParticleSystem::emitDust(const Vec2& position, const Color& color, int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> velDist(-2.0f, 2.0f);
    std::uniform_real_distribution<float> lifeDist(0.3f, 0.8f);
    std::uniform_real_distribution<float> scaleDist(0.2f, 0.5f);
    
    for (int i = 0; i < count; ++i) {
        auto* p = acquireParticle();
        if (!p) break;
        
        p->position = position;
        p->velocity.x = velDist(gen);
        p->velocity.y = std::abs(velDist(gen)) * 0.5f;
        p->velocity.x *= 2.0f;
        p->color = color;
        p->lifetime = lifeDist(gen);
        p->scale = scaleDist(gen);
        p->rotationSpeed = (velDist(gen) - 2.0f) * 2.0f;
    }
}

void ParticleSystem::emitFeathers(const Vec2& position, int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> velDist(-8.0f, 8.0f);
    std::uniform_real_distribution<float> lifeDist(1.0f, 2.5f);
    std::uniform_real_distribution<float> scaleDist(0.4f, 0.8f);
    std::uniform_real_distribution<float> colorDist(0.0f, 1.0f);
    
    for (int i = 0; i < count; ++i) {
        auto* p = acquireParticle();
        if (!p) break;
        
        p->position = position;
        p->velocity.x = velDist(gen);
        p->velocity.y = velDist(gen) - 5.0f;
        p->velocity.y = -std::abs(p->velocity.y);
        p->acceleration.y = 15.0f;
        p->color = {colorDist(gen) * 0.3f + 0.7f, colorDist(gen) * 0.3f + 0.7f, 0.9f, 1.0f};
        p->lifetime = lifeDist(gen);
        p->scale = scaleDist(gen);
        p->rotationSpeed = (velDist(gen) - 2.0f) * 3.0f;
    }
}

void ParticleSystem::emitCoinGlow(const Vec2& position, int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> velDist(-3.0f, 3.0f);
    std::uniform_real_distribution<float> lifeDist(0.2f, 0.5f);
    std::uniform_real_distribution<float> scaleDist(0.3f, 0.6f);
    
    for (int i = 0; i < count; ++i) {
        auto* p = acquireParticle();
        if (!p) break;
        
        p->position = position;
        p->velocity.x = velDist(gen);
        p->velocity.y = velDist(gen) - 2.0f;
        p->color = {1.0f, 0.85f, 0.2f, 1.0f};
        p->lifetime = lifeDist(gen);
        p->scale = scaleDist(gen);
        p->rotationSpeed = 5.0f;
    }
}

void ParticleSystem::update(float dt) {
    for (auto& p : particles_) {
        if (!p.active) continue;
        
        p.age += dt;
        if (p.age >= p.lifetime) {
            p.active = false;
            continue;
        }
        
        p.velocity.x += p.acceleration.x * dt;
        p.velocity.y += p.acceleration.y * dt;
        p.position.x += p.velocity.x * dt;
        p.position.y += p.velocity.y * dt;
        p.rotation += p.rotationSpeed * dt;
        
        // Fade out
        float lifeRatio = p.age / p.lifetime;
        p.color.a = 1.0f - lifeRatio;
    }
}

void ParticleSystem::render(SpriteBatch& batch) {
    const TextureAtlas::Frame* frame = nullptr;
    for (const auto& p : particles_) {
        if (!p.active) continue;
        batch.drawSprite(p.position.x, p.position.y, p.scale, p.scale, frame, p.color);
    }
}

void ParticleSystem::clear() {
    for (auto& p : particles_) {
        p.active = false;
    }
}