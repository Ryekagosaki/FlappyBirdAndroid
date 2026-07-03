#include "ShopSystem.h"
#include <algorithm>

void ShopSystem::init() {
    initializeShopItems();
}

void ShopSystem::initializeShopItems() {
    items_ = {
        {0, "Classic Bird", "Default yellow bird", 0, ShopItemType::BirdSkin, true, true},
        {1, "Blue Sky Bird", "Cool blue variant", 500, ShopItemType::BirdSkin, false, false},
        {2, "Crimson Bird", "Fiery red bird", 800, ShopItemType::BirdSkin, false, false},
        {3, "Purple Phoenix", "Mystical phoenix skin", 1500, ShopItemType::BirdSkin, false, false},
        {4, "Golden Eagle", "Premium eagle skin", 2500, ShopItemType::BirdSkin, false, false},
        {5, "Diamond Trail", "Shiny trail effect", 1000, ShopItemType::TrailEffect, false, false},
        {6, "Fire Trail", "Flaming trail", 1200, ShopItemType::TrailEffect, false, false},
        {7, "Ice Trail", "Frozen trail", 1000, ShopItemType::TrailEffect, false, false},
        {8, "Sunset Background", "Warm sunset theme", 1500, ShopItemType::BackgroundTheme, false, false},
        {9, "Night Background", "Moonlit night theme", 2000, ShopItemType::BackgroundTheme, false, false},
        {10, "Rainbow Background", "Vibrant rainbow theme", 3000, ShopItemType::BackgroundTheme, false, false}
    };
}

ShopItem* ShopSystem::getItem(int itemId) {
    for (auto& item : items_) {
        if (item.id == itemId) {
            return &item;
        }
    }
    return nullptr;
}

const ShopItem* ShopSystem::getItem(int itemId) const {
    for (const auto& item : items_) {
        if (item.id == itemId) {
            return &item;
        }
    }
    return nullptr;
}

bool ShopSystem::canAfford(int itemId, int coins) const {
    auto* item = getItem(itemId);
    if (!item) return false;
    return coins >= item->price;
}

bool ShopSystem::isUnlocked(int itemId) const {
    auto* item = getItem(itemId);
    if (!item) return false;
    return item->unlocked || item->purchased;
}

void ShopSystem::purchaseItem(int itemId) {
    auto* item = getItem(itemId);
    if (!item) return;
    
    item->purchased = true;
    item->unlocked = true;
    
    if (item->type == ShopItemType::BirdSkin) {
        currentSkin_ = itemId;
    }
}

void ShopSystem::unlockItem(int itemId) {
    auto* item = getItem(itemId);
    if (!item) return;
    item->unlocked = true;
}

void ShopSystem::applySkin(int skinId) {
    if (skinId >= 0 && skinId < static_cast<int>(items_.size())) {
        currentSkin_ = skinId;
    }
}