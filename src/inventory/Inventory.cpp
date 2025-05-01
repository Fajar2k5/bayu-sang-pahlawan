#include "../../include/inventory/Inventory.hpp"
#include "../../include/config/ConfigExceptions.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

void Inventory::loadBackpackFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string itemId, rank;
    int row, col, amount;
    while (true) {
        bool valid = reader.getNextInt(row);
        valid &= reader.getNextInt(col);
        valid &= reader.getNextItem(itemId);
        valid &= reader.getNextItem(rank);
        valid &= reader.getNextInt(amount);
        if (!valid) throw ConfigInvalidException(filePath);
        setInventoryElement(row - 1, col - 1, ItemFactory::createItem(itemId, rank).release(), amount);
    }
}

void Inventory::loadEquipmentFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string slot, itemId, rank;
    while (true) {
        bool valid = reader.getNextItem(slot);
        valid &= reader.getNextItem(itemId);
        valid &= reader.getNextItem(rank);
        if (!valid) throw ConfigInvalidException(filePath);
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
#include <stdexcept> // Untuk std::runtime_error

void Inventory::add(Item* item, int amount) {
    int remaining = amount;

    for (auto& slot : backpack) {
        if (slot.first != nullptr && slot.first->getId() == item->getId()) {
            int space = 64 - slot.second;
            if (space > 0) {
                int toAdd = std::min(space, remaining);
                slot.second += toAdd;
                remaining -= toAdd;
                std::cout << "Added " << toAdd << " " << item->getName() << " to existing slot.\n";
                if (remaining == 0) return;
            }
        }
    }
    for (auto& slot : backpack) {
        if (slot.first == nullptr) {
            int toAdd = std::min(64, remaining);
            slot = {item, toAdd};
            remaining -= toAdd;
            std::cout << "Added " << toAdd << " " << item->getName() << " to new slot.\n";
            if (remaining == 0) return;
        }
    }

}



void Inventory::remove(Item* item, int amount) {
    std::vector<std::pair<Item*, int>*> matchingSlots;
    int totalAvailable = 0;

    // Temukan semua slot yang cocok dan hitung total
    for (auto& pair : backpack) {
        if (pair.first != nullptr && pair.first->getId() == item->getId()) {
            matchingSlots.push_back(&pair);
            totalAvailable += pair.second;
        }
    }

    if (matchingSlots.empty()) {
        throw InventoryItemNotFoundException(item->getName());
    }

    if (totalAvailable < amount) {
        throw InventoryFullException();
    }

    std::sort(matchingSlots.begin(), matchingSlots.end(),
        [](const std::pair<Item*, int>* a, const std::pair<Item*, int>* b) {
            return a->second < b->second;
        });

    int remaining = amount;
    for (auto* slot : matchingSlots) {
        if (slot->second >= remaining) {
            slot->second -= remaining;
            remaining = 0;
            break;
        } else {
            remaining -= slot->second;
            slot->second = 0;
        }
    }

    for (auto& pair : backpack) {
        if (pair.second == 0) {
            pair.first = nullptr;
        }
    }

    std::cout << "Removed " << amount << " " << item->getName() << " from backpack.\n";
}



// Menambahkan item ke perlengkapan (equip) pemain
void Inventory::equip(Item* item) {
    if (dynamic_cast<Weapon*>(item)) {
        weapon = dynamic_cast<Weapon*>(item);
        character->getattackDamage().addBonus("weapon", weapon->getBaseDamage());
        for (const auto& effect : weapon->getEffects()) {
            character->addEffect(effect); // Tambahkan semua efek dari senjata
        }
        std::cout << "Equipped " << item->getName() << " as weapon.\n";
    } else if (dynamic_cast<Armor*>(item)) {
        Armor* armorItem = dynamic_cast<Armor*>(item);
        character->getDefense().addBonus(armorItem->getArmorType(), armorItem->getBaseDefense());
        for (const auto& effect : armorItem->getEffects()) {
            character->addEffect(effect); // Tambahkan semua efek dari armor
        }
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
        for (const auto& effect : pendant->getEffects()) {
            character->addEffect(effect); // Tambahkan semua efek dari pendant
        }
        std::cout << "Equipped " << item->getName() << " as pendant.\n";
    } else {
        throw InvalidEquipException(item->getName());
    }
    remove(item, 1); // Hapus item dari backpack setelah equip
}
void Inventory::unequip(Item* item) {
    if (dynamic_cast<Weapon*>(item)) {
        character->getattackDamage().removeBonus("weapon");
        for (const auto& effect : weapon->getEffects()) {
            character->removeEffect(effect); // Hapus semua efek dari senjata
        }
        weapon = nullptr;
        std::cout << "Unequipped weapon.\n";
    } else if (dynamic_cast<Armor*>(item)) {
        Armor* armorItem = dynamic_cast<Armor*>(item);
        character->getDefense().removeBonus(armorItem->getArmorType());
        for (const auto& effect : armorItem->getEffects()) {
            character->removeEffect(effect);
        }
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
        for (const auto& effect : pendant->getEffects()) {
            character->removeEffect(effect); // Hapus semua efek dari pendant
        }
        pendant = nullptr;
        std::cout << "Unequipped pendant.\n";
    } else {
        throw InvalidEquipException(item->getName());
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
void  Inventory::setInventoryElement(int row, int col, Item* item, int amount) {
    if (row < 0 || row >= 4  || col < 0 || col >= 8) {
        throw InventoryException("Invalid row or column index.");
    }
    backpack[row * 8 + col] = {item, amount};
}
