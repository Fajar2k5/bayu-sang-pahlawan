#ifndef ITEM_FACTORY_HPP
#define ITEM_FACTORY_HPP

#include "Armor.hpp"
#include "Weapon.hpp"
#include "Pendant.hpp"
#include "Potion.hpp"
#include "../config/FileReader.hpp"
#include "../effect/EffectFactory.hpp"

#include <map>
#include <string>
#include <vector>
#include <memory>

class ItemFactory {
private:
    static std::map<std::string, std::unique_ptr<Weapon>> weaponRegistry;
    static std::map<std::string, std::unique_ptr<Armor>> armorRegistry;
    static std::map<std::string, std::unique_ptr<Pendant>> pendantRegistry;
    static std::map<std::string, std::unique_ptr<Potion>> potionRegistry;
public:
    static void registerItemsFromFile(const string& filePath);

    // Getter
    static std::vector<std::string> getAllItems();
    static std::vector<std::string> getAllWeapons();
    static std::vector<std::string> getAllArmors();
    static std::vector<std::string> getAllPotions();
    static std::vector<std::string> getAllPendants();
    static std::vector<std::string> getAllPotionsNames();
    static std::vector<Potion*> getAllPotionsObjects();
    static std::vector<Item*> getAllArmorObjects();

    // Register new items
    static void registerWeapon(const Weapon& weapon);
    static void registerArmor(const Armor& armor);
    static void registerPotion(const Potion& potion);
    static void registerPendant(const Pendant& pendant);

    // Create an item of a particular rarity
    static Weapon createWeapon(std::string id, std::string rarity);
    static Armor createArmor(std::string id, std::string rarity);
    static Potion createPotion(std::string id, std::string rarity);
    static Pendant createPendant(std::string id, std::string rarity);
    static unique_ptr<Item> createItem(std::string id, std::string rarity);
};


#endif