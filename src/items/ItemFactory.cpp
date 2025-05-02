#include "../../include/items/ItemFactory.hpp"
#include "../../include/config/ConfigExceptions.hpp"

std::map<std::string, std::unique_ptr<Weapon>> ItemFactory::weaponRegistry;
std::map<std::string, std::unique_ptr<Armor>> ItemFactory::armorRegistry;
std::map<std::string, std::unique_ptr<Pendant>> ItemFactory::pendantRegistry;
std::map<std::string, std::unique_ptr<Potion>> ItemFactory::potionRegistry;

void ItemFactory::registerItemsFromFile(const string& filePath) {
    FileReader reader(filePath);

    string id, name, itemType, rarity;
    while (true) {
        bool valid = reader.getNextItem(id);
        valid &= reader.getNextQuotedString(name);
        valid &= reader.getNextItem(itemType);
        valid &= reader.getNextItem(rarity);
        if (itemType == "Weapon") {
            int damage;
            valid &= reader.getNextInt(damage);
            vector<string> effectsIds = reader.getNextStringList();
            if (!valid) throw ConfigInvalidException(filePath);
            vector<Effect*> effects;
            for (auto it = effectsIds.begin(); it != effectsIds.end(); ++it) {
                effects.push_back(EffectFactory::createEffect(*it, 1).release());
            }
            unique_ptr<Weapon> weapon = make_unique<Weapon>(id, name, rarity, effects, damage);
            ItemFactory::registerWeapon(*weapon);
        } else if (itemType == "Armor") {
            string armorType;
            int baseDefense;
            valid &= reader.getNextItem(armorType);
            valid &= reader.getNextInt(baseDefense);
            vector<string> effectsIds = reader.getNextStringList();
            if (!valid) throw ConfigInvalidException(filePath);
            vector<Effect*> effects;
            for (auto it = effectsIds.begin(); it != effectsIds.end(); ++it) {
                effects.push_back(EffectFactory::createEffect(*it, 1).release());
            }
            unique_ptr<Armor> armor = make_unique<Armor>(id, name, rarity, effects, armorType, baseDefense);
            ItemFactory::registerArmor(*armor);
        } else if (itemType == "Pendant") {
            vector<string> effectsIds = reader.getNextStringList();
            if (!valid) throw ConfigInvalidException(filePath);
            vector<Effect*> effects;
            for (auto it = effectsIds.begin(); it != effectsIds.end(); ++it) {
                effects.push_back(EffectFactory::createEffect(*it, 1).release());
            }
            unique_ptr<Pendant> pendant = make_unique<Pendant>(id, name, rarity, effects);
            ItemFactory::registerPendant(*pendant);
        } else if (itemType == "Potion") {
            vector<string> effectsIds = reader.getNextStringList();
            if (!valid) throw ConfigInvalidException(filePath);
            vector<Effect*> effects;
            for (auto it = effectsIds.begin(); it != effectsIds.end(); ++it) {
                effects.push_back(EffectFactory::createEffect(*it, 1).release());
            }
            unique_ptr<Potion> potion = make_unique<Potion>(id, name, rarity, effects);
            ItemFactory::registerPotion(*potion);
        }

        if (!reader.getNextLine()) break;
    }
}

// Getters
std::vector<std::string> ItemFactory::getAllItems() {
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
std::vector<std::string> ItemFactory::getAllWeapons() { 
    std::vector<std::string> weapons;
    for (const auto& pair : weaponRegistry) {
        weapons.push_back(pair.first);
    }
    return weapons;
}
std::vector<std::string> ItemFactory::getAllArmors() {
    std::vector<std::string> armors;
    for (const auto& pair : armorRegistry) {
        armors.push_back(pair.first);
    }
    return armors;
}
std::vector<std::string> ItemFactory::getAllPotions() {
    std::vector<std::string> potions;
    for (const auto& pair : potionRegistry) {
        potions.push_back(pair.first);
    }
    return potions;
}
std::vector<std::string> ItemFactory::getAllPendants() {
    std::vector<std::string> pendants;
    for (const auto& pair : pendantRegistry) {
        pendants.push_back(pair.first);
    }
    return pendants;
}

// Register new items
void ItemFactory::registerWeapon(const Weapon& weapon) {
    weaponRegistry[weapon.getId()] = std::make_unique<Weapon>(weapon);
}
void ItemFactory::registerArmor(const Armor& armor) {
    armorRegistry[armor.getId()] = std::make_unique<Armor>(armor);
}
void ItemFactory::registerPotion(const Potion& potion) {
    potionRegistry[potion.getId()] = std::make_unique<Potion>(potion);
}
void ItemFactory::registerPendant(const Pendant& pendant) {
    pendantRegistry[pendant.getId()] = std::make_unique<Pendant>(pendant);
}

// Create an item of a particular rarity
Weapon ItemFactory::createWeapon(std::string id, std::string rarity) {
    if (weaponRegistry.find(id) == weaponRegistry.end()) {
        throw std::invalid_argument("Item ID not found in registry: " + id);
    }
    Weapon weapon(*weaponRegistry[id]);
    weapon.setRarity(rarity);
    return weapon;
}
Armor ItemFactory::createArmor(std::string id, std::string rarity) {
    if (armorRegistry.find(id) == armorRegistry.end()) {
        throw std::invalid_argument("Item ID not found in registry: " + id);
    }
    Armor armor(*armorRegistry[id]);
    armor.setRarity(rarity);
    return armor;
}
Potion ItemFactory::createPotion(std::string id, std::string rarity) {
    if (potionRegistry.find(id) == potionRegistry.end()) {
        throw std::invalid_argument("Item ID not found in registry: " + id);
    }
    Potion potion(*potionRegistry[id]);
    potion.setRarity(rarity);
    return potion;
}
Pendant ItemFactory::createPendant(std::string id, std::string rarity) {
    if (pendantRegistry.find(id) == pendantRegistry.end()) {
        throw std::invalid_argument("Item ID not found in registry: " + id);
    }
    Pendant pendant(*pendantRegistry[id]);
    pendant.setRarity(rarity);
    return pendant;
}
unique_ptr<Item> ItemFactory::createItem(std::string id, std::string rarity) {
    unique_ptr<Item> item;
    if (weaponRegistry.find(id) != weaponRegistry.end()) {
        item = make_unique<Weapon>(createWeapon(id, rarity));
    } else if (armorRegistry.find(id) != armorRegistry.end()) {
        item = make_unique<Armor>(createArmor(id, rarity));
    } else if (potionRegistry.find(id) != potionRegistry.end()) {
        item = make_unique<Potion>(createPotion(id, rarity));
    } else if (pendantRegistry.find(id) != pendantRegistry.end()) {
        item = make_unique<Pendant>(createPendant(id, rarity));
    } else {
        throw std::invalid_argument("Item ID not found in registry: " + id);
    }
    return move(item);
}

std::vector<std::string> ItemFactory::getAllPotionsNames() {
    std::vector<std::string> potionsNames;
    for (const auto& pair : potionRegistry) {
        potionsNames.push_back(pair.second.get()->getName());
    }
    return potionsNames;
}

std::vector<Potion*> ItemFactory::getAllPotionsObjects() {
    std::vector<Potion*> potionsObjects;
    for (const auto& pair : potionRegistry) {
        potionsObjects.push_back(pair.second.get());
    }
    return potionsObjects;
}
std::vector<Item*> ItemFactory::getAllArmorObjects() {
    std::vector<Item*> armorsObjects;
    for (const auto& pair : armorRegistry) {
        armorsObjects.push_back(pair.second.get());
    }
    return armorsObjects;
}