#include "../../include/inventory/Inventory.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

void Inventory::loadEquipmentFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string slot, itemId, rank;
    while (true) {
        bool valid = reader.getNextItem(slot);
        valid &= reader.getNextItem(itemId);
        valid &= reader.getNextItem(rank);
        if (!valid) break;
        if (slot == "WEAPON") {
            Item* equipment = new Weapon(ItemFactory::createWeapon(itemId, rank));
            equip(equipment);
        } else if (slot == "ARMOR_BODY") {
            Item* equipment = new Armor(ItemFactory::createArmor(itemId, rank));
            equip(equipment);
        } else if (slot == "ARMOR_FOOT") {
            Item* equipment = new Armor(ItemFactory::createArmor(itemId, rank));
            equip(equipment);
        } else if (slot == "PENDANT") {
            Item* equipment = new Armor(ItemFactory::createArmor(itemId, rank));
            equip(equipment);
        }
    }
}

// Cek apakah item sudah ada di inventory dengan jumlah tertentu
bool Inventory::checkExist(Item* item, int amount) const {
    for (const auto& pair : backpack) {
        if (pair.first == item && pair.second >= amount) {
            return true;
        }
    }
    return false;
}

// Cek apakah item dapat masuk ke inventory berdasarkan kapasitas
bool Inventory::checkFit(Item* item, int amount) const {
    int free = 0;
    for (const auto& pair : backpack) {
        if (pair.first == nullptr) free++;
    }
    return amount <= free;
}

// Cek apakah pemain memiliki cukup gold untuk membeli item
bool Inventory::checkGold(Character& player,int amount) const {
    return player.getGold() >= amount;
}

// Menambah item ke dalam inventory
void Inventory::add(Item* item, int amount) {
    // Cek apakah item dengan ID yang sama sudah ada di backpack
    for (auto& slot : backpack) {
        if (slot.first != nullptr && slot.first->getId() == item->getId()) {
            if (slot.second + amount > 64) {
                slot.second = 64; // Batasi jumlah maksimum item dalam satu slot
                std::cout << "Cannot add more than 64 of the same item.\n";
                return;
            }
            slot.second += amount;
            std::cout << "Added " << min(amount,64) << " " << item->getName() << " to existing slot.\n";
            return;
        }
    }

    // Jika item belum ada, cari slot kosong
    int realAmount = amount;
    for (auto& slot : backpack) {
        if (slot.first == nullptr) {
            if (amount > 64) {
                realAmount = 64; // Batasi jumlah maksimum item dalam satu slot
                std::cout << "Cannot add more than 64 of the same item.\n";
            }
            slot = {item, realAmount};
            std::cout << "Added " << realAmount << " " << item->getName() << " to new slot.\n";
            return;
        }
    }

    std::cout << "Backpack is full. Could not add item.\n";
}

// Menghapus item dari inventory
void Inventory::remove(Item* item, int amount) {
    for (auto& pair : backpack) {
        if (pair.first == item) {
            if (pair.second >= amount) {
                pair.second -= amount;
                std::cout << "Removed " << amount << " " << item->getName() << " from backpack.\n";
                if (pair.second == 0) {
                    // Jika jumlah item habis, hapus dari backpack
                    backpack.erase(std::remove(backpack.begin(), backpack.end(), pair), backpack.end());
                }
                return;
            } else {
                std::cout << "Not enough " << item->getName() << " to remove.\n";
                return;
            }
        }
    }
    std::cout << item->getName() << " not found in backpack.\n";
}

// Menambahkan item ke perlengkapan (equip) pemain
void Inventory::equip(Item* item) {
    if (dynamic_cast<Weapon*>(item)) {
        weapon = dynamic_cast<Weapon*>(item);
        std::cout << "Equipped " << item->getName() << " as weapon.\n";
    } else if (dynamic_cast<Armor*>(item)) {
        Armor* armorItem = dynamic_cast<Armor*>(item);
        if (armorItem->getArmorType() == "Head") {
            headArmor = armorItem;
            std::cout << "Equipped " << item->getName() << " as head armor.\n";
        } else if (armorItem->getArmorType() == "Chest") {
            chestArmor = armorItem;
            std::cout << "Equipped " << item->getName() << " as chest armor.\n";
        } else if (armorItem->getArmorType() == "Leg") {
            legArmor = armorItem;
            std::cout << "Equipped " << item->getName() << " as leg armor.\n";
        }
    } else if (dynamic_cast<Pendant*>(item)) {
        pendant = dynamic_cast<Pendant*>(item);
        std::cout << "Equipped " << item->getName() << " as pendant.\n";
    } else {
        std::cout << "Item cannot be equipped.\n";
    }
    remove(item, 1); // Hapus item dari backpack setelah equip
}
void Inventory::unequip(Item* item) {
    if (dynamic_cast<Weapon*>(item)) {
        weapon = nullptr;
        std::cout << "Unequipped weapon.\n";
    } else if (dynamic_cast<Armor*>(item)) {
        Armor* armorItem = dynamic_cast<Armor*>(item);
        if (armorItem->getArmorType() == "Head") {
            headArmor = nullptr;
            std::cout << "Unequipped head armor.\n";
        } else if (armorItem->getArmorType() == "Chest") {
            chestArmor = nullptr;
            std::cout << "Unequipped chest armor.\n";
        } else if (armorItem->getArmorType() == "Leg") {
            legArmor = nullptr;
            std::cout << "Unequipped leg armor.\n";
        }
    } else if (dynamic_cast<Pendant*>(item)) {
        pendant = nullptr;
        std::cout << "Unequipped pendant.\n";
    } else {
        std::cout << "Item cannot be unequipped.\n";
    }
    add(item, 1); // Kembalikan item ke backpack setelah unequip
}

// Menampilkan isi backpack pemain
void Inventory::displayBackpack() const {
    int rows = 4; // Jumlah baris
    int cols = 8; // Jumlah kolom
    const int cellWidth = 10;
    int emptyCount = 0;

    std::cout << "> BACKPACK\n\n";
    std::cout << "    ====================================[ Penyimpanan ]=====================================\n     ";

    for (char c = 'A'; c < 'A' + cols; ++c) {
        std::cout << std::setw(cellWidth+1) << c<<std::left;
    }
    std::cout << "\n";

    for (int row = 0; row < rows; ++row) {
        std::cout << "   +";
        for (int col = 0; col < cols; ++col)
            std::cout << std::string(cellWidth, '-') << "+";
        std::cout << "\n";

        std::cout << std::setw(2) << (row + 1) << " |";

        for (int col = 0; col < cols; ++col) {
            int idx = row * cols + col;
            Item* item = backpack[idx].first;
            int qty = backpack[idx].second;

            if (item) {
                std::ostringstream ss;
                ss << item->getId().substr(0, 3) << " (" << std::setw(2) << std::setfill('0') << qty << ")";
                std::string content = ss.str();
                content.resize(cellWidth, ' ');
                std::cout << content << "|";
            } else {
                std::cout << std::string(cellWidth, ' ') << "|";
                emptyCount++;
            }
        }
        std::cout << "\n";
    }

    std::cout << "   +";
    for (int col = 0; col < cols; ++col)
        std::cout << std::string(cellWidth, '-') << "+";
    std::cout << "\n";

    std::cout << "\nTotal slot kosong: " << emptyCount << "\n";
}





// Menampilkan perlengkapan yang dipakai pemain
void Inventory::displayEquipment() const {
    std::cout << "===================[ Equipped Item ]====================\n\n";

    std::cout << "Weapon         : ";
    if (weapon) std::cout << weapon->getName();
    else std::cout << "-";
    std::cout << "\n";

    std::cout << "Armor (Kepala) : ";
    if (headArmor) std::cout << headArmor->getName();
    else std::cout << "-";
    std::cout << "\n";

    std::cout << "Armor (Badan)  : ";
    if (chestArmor) std::cout << chestArmor->getName();
    else std::cout << "-";
    std::cout << "\n";

    std::cout << "Armor (Kaki)   : ";
    if (legArmor) std::cout << legArmor->getName();
    else std::cout << "-";
    std::cout << "\n";

    std::cout << "Pendant        : ";
    if (pendant) std::cout << pendant->getName();
    else std::cout << "-";
    std::cout << "\n";
}
