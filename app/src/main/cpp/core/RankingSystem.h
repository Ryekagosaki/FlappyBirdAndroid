#pragma once

#include "TextureAtlas.h"
#include <string>
#include <vector>

enum class RankTier {
    Warrior = 0,
    Elite = 1,
    Master = 2,
    Grandmaster = 3,
    Legend = 4,
    Mythical = 5,
    Godless = 6
};

struct RankInfo {
    RankTier tier;
    std::string name;
    std::string badgeName;
    int minScore;
    int maxScore;
    Color badgeColor;
    Color glowColor;
    bool hasGlow = false;
    bool hasAura = false;
};

class RankingSystem {
public:
    RankingSystem();

    RankTier getRankForScore(int score) const;
    RankInfo getRankInfo(RankTier tier) const;
    RankInfo getCurrentRank(int score) const;
    
    int getScoreForNextRank(int currentScore) const;
    float getRankProgress(int score) const;
    
    const std::vector<RankInfo>& getAllRanks() const { return ranks_; }

private:
    std::vector<RankInfo> ranks_;
};

class SeasonSystem {
public:
    struct SeasonInfo {
        long seasonId = 0;
        long startDate = 0;
        long endDate = 0;
        int highestRankAchieved = 0;
        int rewardCoins = 0;
        bool claimed = false;
    };

    SeasonInfo currentSeason;
    std::vector<SeasonInfo> pastSeasons;

    long getCurrentSeasonId();
    void checkSeasonReset();
    void claimSeasonReward(int coins);
    
    int getSeasonRewardForRank(RankTier tier) const;
    std::string getSeasonName() const;
};

class PlayerData {
public:
    int coins = 0;
    int highestRank = 0;
    int highestScore = 0;
    int totalScore = 0;
    int gamesPlayed = 0;
    int totalPipesPassed = 0;
    long playTimeSeconds = 0;
    int currentSkin = 0;
    std::vector<bool> unlockedSkins;
    std::vector<bool> purchasedItems;
    
    void addCoins(int amount) { coins += amount; }
    void addScore(int score) { 
        totalScore += score; 
        if (score > highestScore) highestScore = score;
    }
    
    void unlockSkin(int skinId) {
        if (skinId >= 0 && skinId < static_cast<int>(unlockedSkins.size())) {
            unlockedSkins[skinId] = true;
        }
    }
    
    bool isSkinUnlocked(int skinId) const {
        if (skinId >= 0 && skinId < static_cast<int>(unlockedSkins.size())) {
            return unlockedSkins[skinId];
        }
        return skinId == 0;
    }
};