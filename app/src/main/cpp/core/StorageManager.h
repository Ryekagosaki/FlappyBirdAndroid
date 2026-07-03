#pragma once

#include <string>
#include <vector>
#include "RankingSystem.h"

class StorageManager {
public:
    struct SaveData {
        int coins = 0;
        int highestRank = 0;
        int highestScore = 0;
        int totalScore = 0;
        int gamesPlayed = 0;
        int totalPipesPassed = 0;
        long playTimeSeconds = 0;
        int currentSkin = 0;
        std::vector<bool> unlockedSkins = std::vector<bool>(16, false);
        std::vector<int> leaderboard;
        long lastLoginDay = 0;
        int consecutiveDays = 0;
        long currentSeasonId = 0;
        SeasonSystem::SeasonInfo seasonInfo;
        int dailyMissions[3] = {0, 0, 0};
        int dailyMissionGoals[3] = {50, 200, 5};
        int dailyMissionRewards[3] = {100, 200, 150};
        long lastDailyMissionReset = 0;
    };

    bool load();
    bool save();
    
    SaveData& getSaveData() { return saveData_; }
    
    void addCoins(int amount) { saveData_.coins += amount; }
    void addScore(int score) {
        saveData_.totalScore += score;
        saveData_.totalPipesPassed += score;
        if (score > saveData_.highestScore) {
            saveData_.highestScore = score;
            RankTier tier = ranking_.getRankForScore(score);
            if (static_cast<int>(tier) > saveData_.highestRank) {
                saveData_.highestRank = static_cast<int>(tier);
            }
        }
    }
    
    int getCoins() const { return saveData_.coins; }
    int getHighestRank() const { return saveData_.highestRank; }
    
    void unlockSkin(int skinId) { saveData_.unlockedSkins[skinId] = true; }
    bool isSkinUnlocked(int skinId) const { 
        return skinId >= 0 && static_cast<size_t>(skinId) < saveData_.unlockedSkins.size() && saveData_.unlockedSkins[skinId]; 
    }
    
    void updateDailyMissions(int pipes, int coins, int games) {
        saveData_.dailyMissions[0] += pipes;
        saveData_.dailyMissions[1] += coins;
        saveData_.dailyMissions[2] += games;
    }
    
    bool checkDailyReset();
    int getDailyStreak() const { return saveData_.consecutiveDays; }
    int getDailyLoginReward() const { return 50 + saveData_.consecutiveDays * 10; }

private:
    SaveData saveData_;
    RankingSystem ranking_;
    
    std::string getSavePath() const;
    void initializeDefaults();
};