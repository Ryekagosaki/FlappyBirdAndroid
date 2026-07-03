#pragma once

#include "TextureAtlas.h"
#include "MathTypes.h"
#include "RankingSystem.h"
#include <string>
#include <vector>

class Renderer;

class BadgeRenderer {
public:
    void renderBadge(Renderer& renderer, const RankInfo& rank, float x, float y, float size, float alpha = 1.0f);
    void renderProgressBar(Renderer& renderer, float x, float y, float width, float height, float progress, const RankInfo& rank);
    void renderLeaderboardPodium(Renderer& renderer, float yBase, int rank, int score);

private:
    void drawShieldShape(Renderer& renderer, float x, float y, float size, const Color& color, int points = 6);
    void drawGemCenter(Renderer& renderer, float x, float y, float size, const Color& gemColor);
    void drawStars(Renderer& renderer, float x, float y, float size, int count);
};