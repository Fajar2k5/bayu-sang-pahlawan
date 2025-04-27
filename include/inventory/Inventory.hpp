#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include <utility> // for std::pair
#include "../items/Item.hpp"
#include "../items/Weapon.hpp"
#include "../items/Armor.hpp"
#include "../items/Potion.hpp"
#include "../items/Pendant.hpp"

class Inventory {
    private:
          // Item dan jumlahnya
        Weapon* weapon = nullptr;
        Armor* headArmor = nullptr;
        Armor* chestArmor = nullptr;
        Armor* legArmor = nullptr;
        Pendant* pendant = nullptr;

        int gold;  // Jumlah gold yang dimiliki pemain

    public:
        std::vector<std::pair<Item*, int>> backpack;
        Inventory(int gold) : backpack(32, {nullptr, 0}), gold(gold) {}

        bool checkExist(Item* item, int amount) const;
        bool checkFit(Item* item, int amount) const;
        bool checkGold(int amount) const;  // Mengecek apakah pemain memiliki cukup gold
        
        void add(Item* item, int amount);
        void remove(Item* item, int amount);
        void equip(Item* item);
        void unequip(Item* item);  // Menghapus item dari perlengkapan pemain

        void displayBackpack() const;
        void displayEquipment() const;
        
        int getGold() const { return gold; }  // Getter untuk gold
        void addGold(int amount) { gold += amount; }  // Menambahkan gold
        void removeGold(int amount) { gold -= amount; }  // Mengurangi gold
        void loadInventory();  // Load inventory dari file
        void loadEquipment();  // Load equipment dari file
};
#endif
