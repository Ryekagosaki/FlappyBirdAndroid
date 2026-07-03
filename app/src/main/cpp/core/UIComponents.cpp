#include "UIComponents.h"
#include <algorithm>
#include <cmath>

void UIManager::init() {
    currentScreen_ = UIScreen::Type::MainMenu;
}

void UIManager::update(float dt) {
    tweenManager_.update(dt);
}

void UIManager::handleTouch(float x, float y) {
    for (auto& button : buttons_) {
        if (x >= button.bounds.x && x <= button.bounds.x + button.bounds.w &&
            y >= button.bounds.y && y <= button.bounds.y + button.bounds.h) {
            button.pressed = true;
            if (button.onClick) {
                button.onClick();
            }
        } else {
            button.pressed = false;
        }
    }
}

void UIManager::render(Renderer& renderer) {
    for (const auto& button : buttons_) {
        const Color& color = button.pressed ? button.pressedColor : button.normalColor;
        renderer.drawSprite({button.bounds, color});
    }
}

void UIManager::renderRankedBadge(Renderer& renderer, const RankInfo& rank, float x, float y, float size) {
    // Shield background
    renderer.drawEllipse({{x, y, size, size * 1.2f}, rank.badgeColor, 32});
    
    // Tier name
    renderer.drawSprite({{x - size * 0.6f, y + size * 0.8f, size * 1.2f, 0.4f}, {1.0f, 1.0f, 1.0f, 1.0f}});
}

void UIManager::renderRankProgress(Renderer& renderer, int score, float x, float y, float width) {
    // Background
    renderer.drawSprite({{x, y, width, 0.2f}, {0.2f, 0.2f, 0.25f, 0.8f}});
    
    // Progress
    float progress = 0.5f; // Would use ranking system
    renderer.drawSprite({{x, y, width * progress, 0.2f}, {1.0f, 0.85f, 0.2f, 1.0f}});
}

void UIManager::renderSeasonInfo(Renderer& renderer, const SeasonSystem& season) {
    // Season banner
    renderer.drawSprite({{0, 0, renderer.worldWidth(), 0.8f}, {0.3f, 0.2f, 0.5f, 0.9f}});
}

void UIManager::renderShopItem(Renderer& renderer, int itemId, const std::string& name, int price, bool unlocked, bool owned, float x, float y) {
    Color bgColor = unlocked ? (owned ? Color{0.3f, 0.7f, 0.3f, 1.0f} : Color{0.5f, 0.5f, 0.6f, 1.0f}) : Color{0.3f, 0.3f, 0.3f, 1.0f};
    renderer.drawSprite({{x, y, 3.0f, 1.0f}, bgColor});
}

void UIManager::renderLeaderboardEntry(Renderer& renderer, int rank, const std::string& playerName, int score, bool showBadge, float x, float y) {
    Color bgColor = {0.15f, 0.2f, 0.3f, 0.8f};
    if (rank == 1) bgColor = {1.0f, 0.85f, 0.2f, 0.9f};
    else if (rank == 2) bgColor = {0.8f, 0.8f, 0.9f, 0.9f};
    else if (rank == 3) bgColor = {0.9f, 0.6f, 0.3f, 0.9f};
    
    renderer.drawSprite({{x, y, 6.0f, 0.6f}, bgColor});
}

float UIManager::animateProgress(float from, float to, float duration) {
    return 0.0f;
}