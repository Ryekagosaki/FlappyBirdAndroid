#pragma once

#include <chrono>
#include <random>
#include <vector>
#include "AudioEngine.h"
#include "BadgeRenderer.h"
#include "ECS.h"
#include "Easing.h"
#include "MathTypes.h"
#include "ParticleSystem.h"
#include "RankingSystem.h"
#include "Renderer.h"
#include "StorageManager.h"
#include "TextureAtlas.h"

enum class GameState {
    MainMenu,
    ModeSelect,
    Playing,
    Paused,
    GameOver,
    RankedReveal,
    Shop,
    Leaderboard,
    SeasonReward
};

enum class GameMode {
    Classic,
    Ranked
};

struct Bird {
    Vec2 position{2.5f, 7.0f};
    Vec2 size{0.72f, 0.56f};
    float velocityY = 0.0f;
    float rotation = 0.0f;

    Rect bounds() const {
        return {position.x - size.x * 0.5f, position.y - size.y * 0.5f, size.x, size.y};
    }
};

struct PipePair {
    float x = 0.0f;
    float gapCenterY = 8.0f;
    float gapHeight = 4.2f;
    bool scored = false;
    bool hasCoin = false;
};

struct BackgroundLayer {
    float scrollSpeed = 0.0f;
    float scrollOffset = 0.0f;
    int textureId = 0;
};

class Game {
public:
    void init();
    void resize(int width, int height);
    void render();
    void touch(float x, float y);
    void startClassic();
    void startRanked();
    void setSkin(int skin);
    void pause();
    void resume();
    void setHighScore(int score);

    int score() const { return score_; }
    int highScore() const { return highScore_; }
    int totalScore() const { return totalScore_; }
    int coins() const { return coins_; }
    bool hasNewHighScore() const { return highScoreDirty_; }
    void clearHighScoreDirty() { highScoreDirty_ = false; }

private:
    Renderer renderer_;
    AudioEngine audio_;
    TextureAtlas atlases_;
    TextureAtlas badgeAtlas_;
    SpriteBatch spriteBatch_;
    ParticleSystem particles_;
    TweenManager tweenManager_;
    StorageManager storage_;
    RankingSystem ranking_;
    BadgeRenderer badgeRenderer_;
    
    GameState state_ = GameState::MainMenu;
    GameMode mode_ = GameMode::Classic;
    
    Bird bird_;
    std::vector<PipePair> pipes_;
    
    std::mt19937 rng_{std::random_device{}()};
    std::chrono::steady_clock::time_point lastFrame_{};

    float accumulator_ = 0.0f;
    float groundHeight_ = 1.25f;
    std::vector<BackgroundLayer> backgroundLayers_;
    
    int score_ = 0;
    int highScore_ = 0;
    int totalScore_ = 0;
    int coins_ = 0;
    
    int skin_ = 0;
    int animationFrame_ = 0;
    float animTimer_ = 0.0f;
    
    bool highScoreDirty_ = false;

    float revealTimer_ = 0.0f;
    bool rankUpNotification_ = false;
    int previousRank_ = 0;
    
    RankInfo currentRankInfo_;
    
    void reset();
    void update(float dt);
    void spawnPipes();
    void recyclePipes();
    void flap();
    void handleCollision();
    
    void renderBackground();
    void renderWorld();
    void renderHud();
    void renderBird();
    void renderPipes();
    void renderRankedReveal();
    void renderParticles();
    
    Rect topPipeRect(const PipePair& pipe) const;
    Rect bottomPipeRect(const PipePair& pipe) const;
    
    float pipeSpeed() const;
    float pipeSpacing() const;
    float pipeGapHeight() const;
};