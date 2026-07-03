#pragma once

#include "Easing.h"
#include "Renderer.h"
#include "RankingSystem.h"
#include <functional>
#include <string>
#include <vector>

struct UIButton {
    Rect bounds;
    std::string label;
    Color normalColor;
    Color pressedColor;
    Color textColor;
    bool pressed = false;
    std::function<void()> onClick;
};

struct UIProgressBar {
    Rect bounds;
    float progress = 0.0f;
    Color backgroundColor;
    Color fillColor;
    Color borderColor;
    bool showText = false;
    std::string text;
};

struct UIScreen {
    enum class Type {
        MainMenu,
        ModeSelect,
        Ranked,
        Shop,
        Leaderboard,
        Settings
    };
    
    Type currentScreen = Type::MainMenu;
    Tween fadeInTween;
    Tween fadeOutTween;
    float alpha = 0.0f;
};

class UIManager {
public:
    void init();
    void update(float dt);
    void render(Renderer& renderer);
    
    void setScreen(UIScreen::Type screen) { currentScreen_ = screen; }
    UIScreen::Type getCurrentScreen() const { return currentScreen_; }
    
    void handleTouch(float x, float y);
    void addButton(const UIButton& button) { buttons_.push_back(button); }
    
    // Ranked mode UI
    void renderRankedBadge(Renderer& renderer, const RankInfo& rank, float x, float y, float size);
    void renderRankProgress(Renderer& renderer, int score, float x, float y, float width);
    void renderSeasonInfo(Renderer& renderer, const SeasonSystem& season);
    
    // Shop UI
    void renderShopItem(Renderer& renderer, int itemId, const std::string& name, int price, bool unlocked, bool owned, float x, float y);
    
    // Leaderboard UI
    void renderLeaderboardEntry(Renderer& renderer, int rank, const std::string& playerName, int score, bool showBadge, float x, float y);
    
    // Animation helpers
    float animateProgress(float from, float to, float duration);
    
private:
    UIScreen::Type currentScreen_;
    std::vector<UIButton> buttons_;
    TweenManager tweenManager_;
};