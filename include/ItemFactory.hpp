#ifndef ITEM_FACTORY_HPP
#define ITEM_FACTORY_HPP

#include "Armor.hpp"
#include "Weapon.hpp"
#include "Pendant.hpp"
#include "Potion.hpp"

#include <map>
#include <string>
#include <vector>
#include <memory>

class ItemFactory {
private:
    std::map<std::string, std::unique_ptr<Weapon>> weaponRegistry;
    std::map<std::string, std::unique_ptr<Armor>> armorRegistry;
    std::map<std::string, std::unique_ptr<Pendant>> pendantRegistry;
    std::map<std::string, std::unique_ptr<Potion>> potionRegistry;
public:
    ItemFactory();

    // Getter
    std::vector<std::string> getAllItems() const;
    std::vector<std::string> getAllWeapons() const;
    std::vector<std::string> getAllArmors() const;
    std::vector<std::string> getAllPotions() const;
    std::vector<std::string> getAllPendants() const;

    // Register new items
    void registerWeapon(const Weapon& weapon);
    void registerArmor(const Armor& armor);
    void registerPotion(const Potion& potion);
    void registerPendant(const Pendant& pendant);

    // Create an item of a particular rarity
    Weapon createWeapon(std::string name, std::string rarity);
    Armor createArmor(std::string name, std::string rarity);
    Potion createPotion(std::string name, std::string rarity);
    Pendant createPendant(std::string name, std::string rarity);
};


#endif