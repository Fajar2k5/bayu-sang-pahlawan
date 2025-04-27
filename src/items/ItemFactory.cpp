#include "../../include/items/ItemFactory.hpp"

ItemFactory::ItemFactory() {
    
}

// Getters
std::vector<std::string> ItemFactory::getAllItems() const {
    std::vector<std::string> allItems;
    allItems.reserve(weaponRegistry.size() + armorRegistry.size() + pendantRegistry.size() + potionRegistry.size());
    auto weapons = getAllWeapons(); 
    allItems.insert(allItems.end(), weapons.begin(), weapons.end());
    auto armors = getAllArmors();
    allItems.insert(allItems.end(), armors.begin(), armors.end());
    auto pendants = getAllPendants();
    allItems.insert(allItems.end(), pendants.begin(), pendants.end());
    auto potions = getAllPotions();
    allItems.insert(allItems.end(), potions.begin(), potions.end());
    return allItems;
}
std::vector<std::string> ItemFactory::getAllWeapons() const { 
    std::vector<std::string> weapons;
    for (const auto& pair : weaponRegistry) {
        weapons.push_back(pair.first);
    }
    return weapons;
}
std::vector<std::string> ItemFactory::getAllArmors() const {
    std::vector<std::string> armors;
    for (const auto& pair : armorRegistry) {
        armors.push_back(pair.first);
    }
    return armors;
}
std::vector<std::string> ItemFactory::getAllPotions() const {
    std::vector<std::string> potions;
    for (const auto& pair : potionRegistry) {
        potions.push_back(pair.first);
    }
    return potions;
}
std::vector<std::string> ItemFactory::getAllPendants() const {
    std::vector<std::string> pendants;
    for (const auto& pair : pendantRegistry) {
        pendants.push_back(pair.first);
    }
    return pendants;
}

// Register new items
void ItemFactory::registerWeapon(const Weapon& weapon) {
    weaponRegistry[weapon.getName()] = std::make_unique<Weapon>(weapon);
}
void ItemFactory::registerArmor(const Armor& armor) {
    armorRegistry[armor.getName()] = std::make_unique<Armor>(armor);
}
void ItemFactory::registerPotion(const Potion& potion) {
    potionRegistry[potion.getName()] = std::make_unique<Potion>(potion);
}
void ItemFactory::registerPendant(const Pendant& pendant) {
    pendantRegistry[pendant.getName()] = std::make_unique<Pendant>(pendant);
}

// Create an item of a particular rarity
Weapon ItemFactory::createWeapon(std::string name, std::string rarity) {
    Weapon weapon(*weaponRegistry[name]);
    weapon.setRarity(rarity);
    return weapon;
}
Armor ItemFactory::createArmor(std::string name, std::string rarity) {
    Armor armor(*armorRegistry[name]);
    armor.setRarity(rarity);
    return armor;
}
Potion ItemFactory::createPotion(std::string name, std::string rarity) {
    Potion potion(*potionRegistry[name]);
    potion.setRarity(rarity);
    return potion;
}
Pendant ItemFactory::createPendant(std::string name, std::string rarity) {
    Pendant pendant(*pendantRegistry[name]);
    pendant.setRarity(rarity);
    return pendant;
}