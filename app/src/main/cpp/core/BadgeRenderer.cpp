#include "BadgeRenderer.h"
#include "Renderer.h"
#include <cmath>

void BadgeRenderer::renderBadge(Renderer& renderer, const RankInfo& rank, float x, float y, float size, float alpha) {
    Color badgeColor = {rank.badgeColor.r, rank.badgeColor.g, rank.badgeColor.b, alpha};
    drawShieldShape(renderer, x, y, size, badgeColor, 6);
    
    switch (rank.tier) {
        case RankTier::Legend:
            drawGemCenter(renderer, x, y, size, {1.0f, 0.8f, 0.2f, alpha});
            break;
        case RankTier::Mythical:
            drawGemCenter(renderer, x, y, size, {0.8f, 0.4f, 1.0f, alpha});
            break;
        case RankTier::Godless:
            drawStars(renderer, x, y, size, 5);
            break;
        default:
            break;
    }
}

void BadgeRenderer::renderProgressBar(Renderer& renderer, float x, float y, float width, float height, float progress, const RankInfo& rank) {
    Color bgColor = {0.2f, 0.2f, 0.25f, 0.8f};
    renderer.drawSprite({Rect{x, y, width, height}, bgColor});
    
    Color fillColor = {rank.badgeColor.r, rank.badgeColor.g, rank.badgeColor.b, 1.0f};
    renderer.drawSprite({{x, y, width * progress, height}, fillColor});
}

void BadgeRenderer::drawShieldShape(Renderer& renderer, float x, float y, float size, const Color& color, int points) {
    renderer.drawEllipse({x, y, size, size * 1.2f}, color, points);
}

void BadgeRenderer::drawGemCenter(Renderer& renderer, float x, float y, float size, const Color& gemColor) {
    renderer.drawSprite({{x - size * 0.15f, y - size * 0.15f, size * 0.3f, size * 0.3f}, gemColor});
}

void BadgeRenderer::drawStars(Renderer& renderer, float x, float y, float size, int count) {
    for (int i = 0; i < count; ++i) {
        float angle = 6.28318530718f * static_cast<float>(i) / count;
        float sx = x + std::cos(angle) * size * 0.6f;
        float sy = y + std::sin(angle) * size * 0.6f;
        renderer.drawSprite({{sx - 0.1f, sy - 0.1f, 0.2f, 0.2f}, {1.0f, 1.0f, 0.5f, 1.0f}});
    }
}

void BadgeRenderer::renderLeaderboardPodium(Renderer& renderer, float yBase, int rank, int score) {
    (void)score;
    float podiumWidth = (rank == 1) ? 1.5f : (rank == 2) ? 1.2f : 1.0f;
    float height = (rank == 1) ? 2.0f : (rank == 2) ? 1.5f : 1.2f;
    float px = (rank == 1) ? 3.0f : (rank == 2) ? 1.2f : 5.0f;
    Color podiumColor = {rank == 1 ? 1.0f : 0.8f, rank == 1 ? 0.85f : 0.8f, rank == 1 ? 0.2f : 0.3f, 1.0f};
    
    renderer.drawSprite({{px, yBase - height, podiumWidth, height}, podiumColor});
}