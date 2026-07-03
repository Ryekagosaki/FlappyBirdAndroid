#pragma once

#include <vector>
#include <string>

enum class ShopItemType {
    BirdSkin,
    TrailEffect,
    BackgroundTheme
};

struct ShopItem {
    int id;
    std::string name;
    std::string description;
    int price;
    ShopItemType type;
    bool purchased = false;
    bool unlocked = false;
};

class ShopSystem {
public:
    void init();
    void purchaseItem(int itemId);
    void unlockItem(int itemId);
    
    const std::vector<ShopItem>& getAllItems() const { return items_; }
    ShopItem* getItem(int itemId);
    const ShopItem* getItem(int itemId) const;
    
    bool canAfford(int itemId, int coins) const;
    bool isUnlocked(int itemId) const;
    
    void applySkin(int skinId);
    int getCurrentSkin() const { return currentSkin_; }
    
private:
    std::vector<ShopItem> items_;
    int currentSkin_ = 0;
    
    void initializeShopItems();
};