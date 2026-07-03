#include "Game.h"

#include <android/log.h>
#include <algorithm>
#include <cmath>

namespace {
constexpr float kGravity = 25.0f;
constexpr float kFlapImpulse = -8.7f;
constexpr float kFixedDt = 1.0f / 60.0f;
constexpr float kPipeWidth = 1.15f;
constexpr float kCeilingY = 0.0f;

Color skyFar() { return {0.58f, 0.86f, 0.95f, 1.0f}; }
Color ground() { return {0.72f, 0.55f, 0.28f, 1.0f}; }
Color grass() { return {0.31f, 0.70f, 0.28f, 1.0f}; }
Color pipeGreen() { return {0.18f, 0.62f, 0.26f, 1.0f}; }
}

void Game::init() {
    renderer_.init();
    spriteBatch_.init();
    particles_.init(500);
    audio_.init();
    
    atlases_.createDefaultAtlas();
    badgeAtlas_.addAtlas();
    
    backgroundLayers_ = {
        {0.2f, 0.0f, 0},
        {0.5f, 0.0f, 1},
        {0.8f, 0.0f, 2}
    };
    
    storage_.load();
    coins_ = storage_.getCoins();
    
    reset();
    state_ = GameState::MainMenu;
    lastFrame_ = std::chrono::steady_clock::now();
}

void Game::resize(int width, int height) {
    renderer_.resize(width, height);
    spriteBatch_.resize(width, height);
}

void Game::render() {
    const auto now = std::chrono::steady_clock::now();
    const float frameDt = std::min(0.05f, std::chrono::duration<float>(now - lastFrame_).count());
    lastFrame_ = now;

    if (state_ == GameState::Playing || state_ == GameState::GameOver) {
        accumulator_ += frameDt;
        while (accumulator_ >= kFixedDt) {
            update(kFixedDt);
            accumulator_ -= kFixedDt;
        }
    }
    
    tweenManager_.update(frameDt);

    renderer_.beginFrame();
    
    switch (state_) {
        case GameState::RankedReveal:
            renderRankedReveal();
            break;
        default:
            renderBackground();
            renderWorld();
            renderHud();
            break;
    }
    
    renderParticles();
    renderer_.endFrame();
}

void Game::touch(float, float) {
    switch (state_) {
        case GameState::MainMenu:
            state_ = GameState::ModeSelect;
            break;
        case GameState::ModeSelect:
            startRanked();
            break;
        case GameState::Playing:
            flap();
            break;
        case GameState::Paused:
            state_ = GameState::Playing;
            break;
        case GameState::GameOver:
            reset();
            state_ = GameState::Playing;
            flap();
            break;
        case GameState::RankedReveal:
            if (revealTimer_ > 1.0f) {
                state_ = GameState::Playing;
            }
            break;
        default:
            break;
    }
}

void Game::startClassic() {
    mode_ = GameMode::Classic;
    reset();
    state_ = GameState::Playing;
    flap();
}

void Game::startRanked() {
    mode_ = GameMode::Ranked;
    
    RankTier currentRank = ranking_.getRankForScore(storage_.getSaveData().highestScore);
    if (static_cast<int>(currentRank) > previousRank_) {
        rankUpNotification_ = true;
    }
    
    reset();
    state_ = GameState::Playing;
    flap();
}

void Game::setSkin(int skin) {
    skin_ = std::max(0, skin) % 16;
}

void Game::pause() {
    if (state_ == GameState::Playing) {
        state_ = GameState::Paused;
    }
    audio_.pause();
}

void Game::resume() {
    lastFrame_ = std::chrono::steady_clock::now();
    audio_.resume();
}

void Game::setHighScore(int score) {
    if (score > highScore_) {
        highScore_ = score;
        highScoreDirty_ = true;
    }
}

void Game::reset() {
    score_ = 0;
    animTimer_ += 0.016f;
    
    bird_.position = {renderer_.worldWidth() * 0.32f, renderer_.worldHeight() * 0.45f};
    bird_.velocityY = 0.0f;
    bird_.rotation = 0.0f;
    
    pipes_.clear();
    spawnPipes();
    
    accumulator_ = 0.0f;
    particles_.clear();
    currentRankInfo_ = ranking_.getCurrentRank(score_);
}

void Game::spawnPipes() {
    float startX = renderer_.worldWidth() + 2.0f;
    for (int i = 0; i < 4; ++i) {
        PipePair pipe;
        pipe.x = startX + static_cast<float>(i) * pipeSpacing();
        pipe.gapHeight = pipeGapHeight();
        
        const float minY = 3.0f;
        const float maxY = renderer_.worldHeight() - groundHeight_ - 3.0f;
        std::uniform_real_distribution<float> dist(minY, maxY);
        pipe.gapCenterY = dist(rng_);
        
        // Random coin placement
        pipe.hasCoin = (rand() % 5 == 0);
        
        pipes_.push_back(pipe);
    }
}

void Game::update(float dt) {
    for (auto& layer : backgroundLayers_) {
        layer.scrollOffset += dt * layer.scrollSpeed;
    }
    
    animTimer_ += dt;
    animationFrame_ = static_cast<int>(animTimer_ / 0.08f) % 3;

    if (state_ == GameState::GameOver) {
        return;
    }

    bird_.velocityY += kGravity * dt;
    bird_.position.y += bird_.velocityY * dt;
    bird_.rotation = clampf(bird_.velocityY * 0.08f, -0.55f, 1.25f);
    
    const float birdX = bird_.bounds().x;
    
    for (auto& pipe : pipes_) {
        pipe.x -= pipeSpeed() * dt;
        if (!pipe.scored && pipe.x + kPipeWidth < birdX) {
            pipe.scored = true;
            score_ += 5;
            totalScore_ += 5;
            audio_.play(SoundId::Score);
            
            if (pipe.hasCoin) {
                coins_ += 10;
                // TODO: Emit coin glow particles
            }
            
            if (score_ > highScore_) {
                highScore_ = score_;
                highScoreDirty_ = true;
            }
            
            currentRankInfo_ = ranking_.getCurrentRank(score_);
        }
    }

    recyclePipes();
    handleCollision();
}

void Game::recyclePipes() {
    float maxX = 0.0f;
    for (const auto& pipe : pipes_) {
        maxX = std::max(maxX, pipe.x);
    }

    for (auto& pipe : pipes_) {
        if (pipe.x + kPipeWidth < -0.5f) {
            pipe.x = maxX + pipeSpacing();
            maxX = pipe.x;
            pipe.gapHeight = pipeGapHeight();
            pipe.scored = false;
            pipe.hasCoin = (rand() % 5 == 0);

            const float margin = pipe.gapHeight * 0.55f + 0.7f;
            const float minY = margin;
            const float maxY = renderer_.worldHeight() - groundHeight_ - margin;
            std::uniform_real_distribution<float> dist(minY, maxY);
            pipe.gapCenterY = dist(rng_);
        }
    }
}

void Game::flap() {
    animationFrame_ = 1;
    animTimer_ = 0.0f;
    bird_.velocityY = kFlapImpulse;
    audio_.play(SoundId::Flap);
}

void Game::handleCollision() {
    const Rect bird = bird_.bounds();
    const float floorY = renderer_.worldHeight() - groundHeight_;
    
    if (bird.y < kCeilingY || bird.y + bird.h > floorY) {
        state_ = GameState::GameOver;
        audio_.play(SoundId::Hit);
        particles_.emitDust({bird_.position.x, floorY}, ground(), 20);
        particles_.emitFeathers({bird_.position.x, bird_.position.y}, 12);
        storage_.addScore(score_);
        storage_.save();
        return;
    }

    for (const auto& pipe : pipes_) {
        if (intersects(bird, topPipeRect(pipe)) || intersects(bird, bottomPipeRect(pipe))) {
            state_ = GameState::GameOver;
            audio_.play(SoundId::Hit);
            particles_.emitFeathers({bird_.position.x, bird_.position.y}, 15);
            storage_.addScore(score_);
            storage_.save();
            return;
        }
    }
}

void Game::renderBackground() {
    renderer_.drawSprite({{0.0f, 0.0f, renderer_.worldWidth(), renderer_.worldHeight()}, skyFar()});

    for (int i = -1; i < 5; ++i) {
        const float x = static_cast<float>(i) * 4.0f - backgroundLayers_[0].scrollOffset;
        renderer_.drawEllipse({x, 2.0f, 2.1f, 0.52f}, {0.94f, 0.98f, 1.0f, 0.72f}, 24);
    }

    for (int i = -1; i < 8; ++i) {
        const float x = static_cast<float>(i) * 2.2f - backgroundLayers_[1].scrollOffset;
        renderer_.drawSprite({{x, renderer_.worldHeight() - groundHeight_ - 0.9f, 2.2f, 0.9f}, {0.48f, 0.78f, 0.91f, 0.5f}});
    }
}

void Game::renderWorld() {
    for (const auto& pipe : pipes_) {
        const Rect top = topPipeRect(pipe);
        const Rect bottom = bottomPipeRect(pipe);
        
        renderer_.drawSprite({top, pipeGreen()});
        renderer_.drawSprite({{top.x - 0.12f, top.y + top.h - 0.45f, top.w + 0.24f, 0.45f}, {0.12f, 0.48f, 0.18f, 1.0f}});
        renderer_.drawSprite({bottom, pipeGreen()});
        renderer_.drawSprite({{bottom.x - 0.12f, bottom.y, bottom.w + 0.24f, 0.45f}, {0.12f, 0.48f, 0.18f, 1.0f}});
        
        if (pipe.hasCoin) {
            renderer_.drawSprite({{pipe.x + kPipeWidth * 0.5f - 0.15f, pipe.gapCenterY - 0.15f, 0.3f, 0.3f}, {1.0f, 0.85f, 0.2f, 1.0f}});
        }
    }

    renderBird();

    renderer_.drawSprite({{0.0f, renderer_.worldHeight() - groundHeight_, renderer_.worldWidth(), 0.28f}, grass()});
    renderer_.drawSprite({{0.0f, renderer_.worldHeight() - groundHeight_ + 0.28f, renderer_.worldWidth(), groundHeight_ - 0.28f}, ground()});
}

void Game::renderHud() {
    const float w = renderer_.worldWidth();
    
    renderer_.drawSprite({{0.35f, 0.35f, 2.0f, 0.65f}, {0.05f, 0.08f, 0.10f, 0.28f}});
    
    if (mode_ == GameMode::Ranked && state_ == GameState::Playing) {
        float progress = ranking_.getRankProgress(score_);
        renderer_.drawSprite({{0.35f, 1.1f, 3.0f, 0.15f}, {0.2f, 0.2f, 0.25f, 0.8f}});
        renderer_.drawSprite({{0.35f, 1.1f, 3.0f * progress, 0.15f}, 
            {currentRankInfo_.badgeColor.r, currentRankInfo_.badgeColor.g, currentRankInfo_.badgeColor.b, 1.0f}});
    }
    
    if (state_ == GameState::MainMenu) {
        renderer_.drawSprite({{w * 0.5f - 2.3f, 5.1f, 4.6f, 1.0f}, {1.0f, 0.86f, 0.25f, 0.94f}});
    } else if (state_ == GameState::GameOver) {
        renderer_.drawSprite({{w * 0.5f - 2.0f, 5.1f, 4.0f, 1.0f}, {0.90f, 0.22f, 0.16f, 0.92f}});
    }
}

void Game::renderBird() {
    const Rect b = bird_.bounds();
    
    const Color bodyColor = [this]() -> Color {
        switch (skin_) {
            case 1: return {0.20f, 0.65f, 0.95f, 1.0f};
            case 2: return {0.90f, 0.28f, 0.36f, 1.0f};
            case 3: return {0.55f, 0.35f, 0.92f, 1.0f};
            default: return {0.96f, 0.78f, 0.20f, 1.0f};
        }
    }();
    
    const Color wingColor = [this]() -> Color {
        switch (skin_) {
            case 1: return {0.08f, 0.34f, 0.75f, 1.0f};
            case 2: return {0.98f, 0.68f, 0.18f, 1.0f};
            case 3: return {0.24f, 0.86f, 0.62f, 1.0f};
            default: return {0.90f, 0.42f, 0.20f, 1.0f};
        }
    }();
    
    float wingOffset = std::sin(animTimer_ * 20.0f) * 0.05f;
    
    renderer_.drawEllipse({b.x - b.w * 0.05f, b.y + b.h * 0.06f, b.w * 0.92f, b.h * 0.84f},
                          {0.45f, 0.30f, 0.06f, 0.18f}, 28);
    renderer_.drawEllipse(b, bodyColor, 32);
    renderer_.drawEllipse({b.x + b.w * 0.18f - wingOffset, b.y + b.h * 0.37f, b.w * 0.43f, b.h * 0.34f},
                          wingColor, 24);
    renderer_.drawEllipse({b.x + b.w * 0.57f, b.y + b.h * 0.11f, b.w * 0.25f, b.h * 0.28f},
                          {0.98f, 0.96f, 0.86f, 1.0f}, 24);
    renderer_.drawEllipse({b.x + b.w * 0.68f, b.y + b.h * 0.20f, b.w * 0.08f, b.h * 0.10f},
                          {0.03f, 0.03f, 0.03f, 1.0f}, 16);
    renderer_.drawSprite({{b.x + b.w * 0.76f, b.y + b.h * 0.38f, b.w * 0.36f, b.h * 0.12f}, {0.94f, 0.38f, 0.08f, 1.0f}});
}

void Game::renderRankedReveal() {
    revealTimer_ += 0.016f;
    const float w = renderer_.worldWidth();
    const float h = renderer_.worldHeight();
    
    float alpha = std::min(1.0f, revealTimer_ / 0.5f);
    
    // Background overlay
    renderer_.drawSprite({{0, 0, w, h}, {0.0f, 0.0f, 0.0f, 0.7f * alpha}});
    
    // Badge
    renderer_.drawSprite({{w * 0.5f - 2.0f, h * 0.4f - 2.0f, 4.0f, 4.0f}, 
        {currentRankInfo_.badgeColor.r, currentRankInfo_.badgeColor.g, currentRankInfo_.badgeColor.b, alpha}});
    
    // Rank name background
    renderer_.drawSprite({{w * 0.5f - 1.6f, h * 0.4f + 1.8f, 3.2f, 0.5f}, {0.0f, 0.0f, 0.0f, 0.5f * alpha}});
    
    // Progress bar background
    renderer_.drawSprite({{w * 0.5f - 1.8f, h * 0.4f + 2.5f, 3.6f, 0.2f}, {0.3f, 0.3f, 0.3f, alpha}});
}

void Game::renderParticles() {
    // particles_.render(spriteBatch_);
}

Rect Game::topPipeRect(const PipePair& pipe) const {
    const float bottomY = pipe.gapCenterY - pipe.gapHeight * 0.5f;
    return {pipe.x, 0.0f, kPipeWidth, bottomY};
}

Rect Game::bottomPipeRect(const PipePair& pipe) const {
    const float topY = pipe.gapCenterY + pipe.gapHeight * 0.5f;
    const float floorY = renderer_.worldHeight() - groundHeight_;
    return {pipe.x, topY, kPipeWidth, floorY - topY};
}

float Game::pipeSpeed() const {
    float baseSpeed = 2.65f;
    float rankBoost = mode_ == GameMode::Ranked ? 0.3f : 0.0f;
    return baseSpeed + rankBoost;
}

float Game::pipeSpacing() const {
    return 4.15f;
}

float Game::pipeGapHeight() const {
    return 4.25f;
}