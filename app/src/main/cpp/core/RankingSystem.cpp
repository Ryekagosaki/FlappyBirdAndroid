#include "RankingSystem.h"
#include <time.h>
#include <algorithm>

RankingSystem::RankingSystem() {
    ranks_ = {
        {RankTier::Warrior, "Warrior", "bronze_eagle", 0, 100, {0.72f, 0.45f, 0.20f, 1.0f}, {1.0f, 0.6f, 0.2f, 0.5f}, false, false},
        {RankTier::Elite, "Elite", "silver_ram", 100, 200, {0.75f, 0.76f, 0.78f, 1.0f}, {0.9f, 0.9f, 1.0f, 0.5f}, false, false},
        {RankTier::Master, "Master", "gold_lion", 200, 400, {1.0f, 0.84f, 0.15f, 1.0f}, {1.0f, 0.95f, 0.3f, 0.6f}, false, false},
        {RankTier::Grandmaster, "Grandmaster", "silver_wolf", 400, 600, {0.9f, 0.92f, 0.95f, 1.0f}, {0.5f, 0.7f, 1.0f, 0.6f}, true, false},
        {RankTier::Legend, "Legend", "red_lion_gem", 600, 1200, {0.95f, 0.2f, 0.15f, 1.0f}, {1.0f, 0.3f, 0.3f, 0.7f}, true, false},
        {RankTier::Mythical, "Mythical", "purple_dragon", 1200, 5000, {0.6f, 0.2f, 0.9f, 1.0f}, {0.8f, 0.4f, 1.0f, 0.7f}, true, false},
        {RankTier::Godless, "Godless", "divine_golden", 5000, 120000, {1.0f, 0.9f, 0.3f, 1.0f}, {1.0f, 1.0f, 0.6f, 0.9f}, true, true}
    };
}

RankTier RankingSystem::getRankForScore(int score) const {
    for (int i = static_cast<int>(ranks_.size()) - 1; i >= 0; --i) {
        if (score >= ranks_[i].minScore) {
            return static_cast<RankTier>(i);
        }
    }
    return RankTier::Warrior;
}

RankInfo RankingSystem::getRankInfo(RankTier tier) const {
    int index = static_cast<int>(tier);
    if (index >= 0 && index < static_cast<int>(ranks_.size())) {
        return ranks_[index];
    }
    return ranks_[0];
}

RankInfo RankingSystem::getCurrentRank(int score) const {
    return getRankInfo(getRankForScore(score));
}

int RankingSystem::getScoreForNextRank(int currentScore) const {
    for (const auto& rank : ranks_) {
        if (currentScore < rank.maxScore) {
            return rank.minScore - currentScore;
        }
    }
    return 0;
}

float RankingSystem::getRankProgress(int score) const {
    RankInfo current = getCurrentRank(score);
    int range = current.maxScore - current.minScore;
    int progress = score - current.minScore;
    return range > 0 ? static_cast<float>(progress) / range : 1.0f;
}

long SeasonSystem::getCurrentSeasonId() {
    time_t now = time(nullptr);
    struct tm* tm = localtime(&now);
    return (tm->tm_year + 1900) * 100 + (tm->tm_mon + 1);
}

void SeasonSystem::checkSeasonReset() {
    long currentSeasonId = getCurrentSeasonId();
    if (currentSeason.seasonId != 0 && currentSeason.seasonId != currentSeasonId) {
        pastSeasons.push_back(currentSeason);
        currentSeason = {};
        currentSeason.seasonId = currentSeasonId;
        currentSeason.startDate = time(nullptr);
    }
    if (currentSeason.seasonId == 0) {
        currentSeason.seasonId = currentSeasonId;
        currentSeason.startDate = time(nullptr);
    }
}

void SeasonSystem::claimSeasonReward(int coins) {
    if (currentSeason.claimed) return;
    currentSeason.rewardCoins = coins;
    currentSeason.claimed = true;
}

int SeasonSystem::getSeasonRewardForRank(RankTier tier) const {
    switch (tier) {
        case RankTier::Warrior: return 50;
        case RankTier::Elite: return 100;
        case RankTier::Master: return 250;
        case RankTier::Grandmaster: return 500;
        case RankTier::Legend: return 1000;
        case RankTier::Mythical: return 2500;
        case RankTier::Godless: return 10000;
        default: return 0;
    }
}

std::string SeasonSystem::getSeasonName() const {
    return "Season " + std::to_string(currentSeason.seasonId);
}