#ifndef _SHOP_H_
#define _SHOP_H_
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "Item.h"
#include "Weapon.h"
#include "Armor.h"
#include "Potion.h"
#include "Pendant.h"
#include "Inventory.h"

class Shop {
private:
    std::map<Item*, int> weaponStocks;
    std::map<Item*, int> armorStocks;
    std::map<Item*, int> potionStocks;
    std::map<Item*, int> pendantStocks;
    std::map<std::string, int> rarityPriceFactors;

public:
    Shop();

    const std::map<Item*, int>& getWeaponStocks() const;
    const std::map<Item*, int>& getArmorStocks() const;
    const std::map<Item*, int>& getPotionStocks() const;
    const std::map<Item*, int>& getPendantStocks() const;

    void restock();
    void buyItem(Item* item, Inventory& playerInventory,int amount);
    void sellItem(const Item& item, Inventory& playerInventory, int amount);
    void display(const std::string& type) const;
    int calculatePrice(const Item& item) const; 
    void loadShop();
    
};

#endif
