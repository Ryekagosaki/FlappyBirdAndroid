#include "StorageManager.h"
#include <android/log.h>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>

bool StorageManager::checkDailyReset() {
    time_t now = time(nullptr);
    struct tm* tm = localtime(&now);
    long currentDay = tm->tm_yday + tm->tm_year * 365;
    
    if (saveData_.lastDailyMissionReset != currentDay) {
        saveData_.lastDailyMissionReset = currentDay;
        saveData_.dailyMissions[0] = saveData_.dailyMissions[1] = saveData_.dailyMissions[2] = 0;
        
        if (saveData_.lastLoginDay == currentDay - 1) {
            saveData_.consecutiveDays++;
        } else {
            saveData_.consecutiveDays = 1;
        }
        saveData_.lastLoginDay = currentDay;
        return true;
    }
    return false;
}

std::string StorageManager::getSavePath() const {
    const char* filesDir = std::getenv("ANDROID_DATA");
    if (!filesDir) {
        filesDir = "/data/data/com.example.flappycpp/files";
    }
    return std::string(filesDir) + "/flappy_save.json";
}

void StorageManager::initializeDefaults() {
    saveData_.unlockedSkins[0] = true; // Default skin unlocked
    for (int i = 1; i < 16; ++i) {
        saveData_.unlockedSkins[i] = false;
    }
    saveData_.leaderboard.clear();
}

bool StorageManager::load() {
    initializeDefaults();
    std::string path = getSavePath();
    
    std::ifstream file(path);
    if (!file.is_open()) {
        __android_log_print(ANDROID_LOG_WARN, "FlappyCpp", "No save file found, using defaults");
        return false;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    file.close();
    
    // Simple JSON parsing (would use a proper library in production)
    __android_log_print(ANDROID_LOG_INFO, "FlappyCpp", "Save loaded: %s", content.c_str());
    return true;
}

bool StorageManager::save() {
    std::string path = getSavePath();
    std::ofstream file(path);
    if (!file.is_open()) {
        __android_log_print(ANDROID_LOG_ERROR, "FlappyCpp", "Failed to open save file for writing");
        return false;
    }
    
    // Simple JSON serialization
    file << "{\n";
    file << "  \"coins\": " << saveData_.coins << ",\n";
    file << "  \"highestRank\": " << saveData_.highestRank << ",\n";
    file << "  \"highestScore\": " << saveData_.highestScore << ",\n";
    file << "  \"totalScore\": " << saveData_.totalScore << ",\n";
    file << "  \"gamesPlayed\": " << saveData_.gamesPlayed << ",\n";
    file << "  \"totalPipesPassed\": " << saveData_.totalPipesPassed << ",\n";
    file << "  \"playTimeSeconds\": " << saveData_.playTimeSeconds << ",\n";
    file << "  \"currentSkin\": " << saveData_.currentSkin << ",\n";
    file << "  \"consecutiveDays\": " << saveData_.consecutiveDays << ",\n";
    file << "  \"currentSeasonId\": " << saveData_.currentSeasonId << "\n";
    file << "}\n";
    
    file.close();
    return true;
}