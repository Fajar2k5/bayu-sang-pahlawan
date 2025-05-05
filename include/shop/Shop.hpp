#ifndef _SHOP_H_
#define _SHOP_H_
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "../items/Item.hpp"
#include "../items/Weapon.hpp"
#include "../items/Armor.hpp"
#include "../items/Potion.hpp"
#include "../items/Pendant.hpp"
#include "../inventory/Inventory.hpp"
#include "../unit/character/character.hpp"
#include "../config/FileReader.hpp"
#include "../config/FileWriter.hpp"
#include "../items/ItemFactory.hpp"
#include "ShopException.hpp"
#include "../config/ConfigExceptions.hpp"

class Shop {
private:
    std::map<Item*, int> weaponStocks;
    std::map<Item*, int> armorStocks;
    std::map<Item*, int> potionStocks;
    std::map<Item*, int> pendantStocks;
    std::map<std::string, int> itemPrices;
    std::map<std::string, int> rarityPriceFactors;

public:
    Shop();
    ~Shop();

    const std::map<Item*, int>& getWeaponStocks() const;
    const std::map<Item*, int>& getArmorStocks() const;
    const std::map<Item*, int>& getPotionStocks() const;
    const std::map<Item*, int>& getPendantStocks() const;
    const std::map<std::string, int>& getItemPrices() const;

    void saveToFile(const std::string& filePath);
    void loadFromFile(const std::string& filePath);

    void restock();
    void buyItem(Character& player, string itemID, string rarity, Inventory& playerInventory,int amount);
    void sellItem(Character& player, string itemID, Inventory& playerInventory, int amount);
    void display(const std::string& type) const;
    int calculatePrice(const Item& item) const; 
    void loadShop();
    void addStock(Item* item, int amount);
    int calculateStats(int baseDamage, string rarity) const;
    void resetShop();
    
};

#endif
