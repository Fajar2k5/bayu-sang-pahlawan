#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include <utility> // for std::pair
#include "../items/Item.hpp"
#include "../items/Weapon.hpp"
#include "../items/Armor.hpp"
#include "../items/Potion.hpp"
#include "../items/Pendant.hpp"
#include "../unit/character/character.hpp"
#include "../config/FileReader.hpp"
#include "../config/FileWriter.hpp"
#include "../items/ItemFactory.hpp"
#include "InventoryException.hpp"

class Inventory {
    private:
          // Item dan jumlahnya
        Weapon* weapon = nullptr;
        Armor* headArmor = nullptr;
        Armor* chestArmor = nullptr;
        Armor* legArmor = nullptr;
        Pendant* pendant = nullptr;
        Character* character = nullptr;

    public:
        std::vector<std::pair<Item*, int>> backpack;

        Inventory(Character* caller): character(caller), backpack(32, {nullptr, 0}) {}
        Inventory(): backpack(32,{nullptr, 0}){};

        void saveBackpackToFile(const std::string& filePath) const;
        void saveEquipmentToFile(const std::string& filePath) const;
        void loadBackpackFromFile(const std::string& filePath);
        void loadEquipmentFromFile(const std::string& filePath);

        bool checkExist(Item* item, int amount) const;
        bool checkExistAny(Item* item) const;  // Mengecek apakah item ada di inventory
        bool checkFit(Item* item, int amount) const;
        bool checkGold(Character& player,int amount) const;  // Mengecek apakah pemain memiliki cukup gold
        
        void add(Item* item, int amount);
        void remove(Item* item, int amount);
        void equip(Item* item);
        void unequip(Item* item);  // Menghapus item dari perlengkapan pemain

        void displayBackpack() const;
        void displayEquipment() const;
        void setCharacter(Character* character) { this->character = character; }  // Setter untuk karakter
        Item* searchItem(const std::string& itemID, string rarity) const;  // Mencari item berdasarkan ID
        void getItemInfo(const std::string& itemID) const;  // Menampilkan informasi item berdasarkan ID
        Item* getItemFromRowCol(int row, int col) const;  // Menampilkan item berdasarkan baris dan kolom
        
        void setInventoryElement(int row, int col, Item* item, int amount);
        Item* getUnequippedItemFromEquipment(string equipmentType) const;
        int getItemAmount(int row, int col) const;
};
#endif
