#include "../../include/inventory/Inventory.hpp"
#include "../../include/config/ConfigExceptions.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

Inventory::~Inventory() {
    for (auto& pair : backpack) {
        delete pair.first;
    }
    backpack.clear();
    delete weapon;
    delete headArmor;
    delete chestArmor;
    delete legArmor;
    delete pendant;
    delete character;
}

void Inventory::saveBackpackToFile(const std::string& filePath) const {
    FileWriter writer(filePath);

    bool isFirst = true;
    for (int i = 0; i < backpack.size(); i++) {
        if (backpack[i].first == nullptr) continue;
        if (!isFirst) {
            writer.endLine();
        } else {
            isFirst = false;
        }
        writer.writeInt(i / 8);
        writer.writeInt(i % 8);
        writer.writeItem(backpack[i].first->getId());
        writer.writeItem(backpack[i].first->getRarity());
        writer.writeInt(backpack[i].second);
    }
}

void Inventory::saveEquipmentToFile(const std::string& filePath) const {
    FileWriter writer(filePath);

    writer.writeItem("WEAPON");
    if (weapon != nullptr) {
        writer.writeItem(weapon->getId());
        writer.writeItem(weapon->getRarity());
    } else {
        writer.writeItem("NONE");
    }
    writer.endLine();
    writer.writeItem("ARMOR_HEAD");
    if (headArmor != nullptr) {
        writer.writeItem(headArmor->getId());
        writer.writeItem(headArmor->getRarity());
    } else {
        writer.writeItem("NONE");
    }
    writer.endLine();
    writer.writeItem("ARMOR_CHEST");
    if (chestArmor != nullptr) {
        writer.writeItem(chestArmor->getId());
        writer.writeItem(chestArmor->getRarity());
    } else {
        writer.writeItem("NONE");
    }
    writer.endLine();
    writer.writeItem("ARMOR_LEG");
    if (legArmor != nullptr) {
        writer.writeItem(legArmor->getId());
        writer.writeItem(legArmor->getRarity());
    } else {
        writer.writeItem("NONE");
    }
    writer.endLine();
    writer.writeItem("PENDANT");
    if (pendant != nullptr) {
        writer.writeItem(pendant->getId());
        writer.writeItem(pendant->getRarity());
    } else {
        writer.writeItem("NONE");
    }
}

void Inventory::loadBackpackFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string itemId, rank;
    int row, col, amount;
    bool isFirst = true;
    while (true) {
        bool valid = reader.getNextInt(row);
        if (!valid && isFirst) break;
        valid &= reader.getNextInt(col);
        valid &= reader.getNextItem(itemId);
        valid &= reader.getNextItem(rank);
        valid &= reader.getNextInt(amount);
        if (!valid) throw ConfigInvalidException(filePath);
        setInventoryElement(row, col, ItemFactory::createItem(itemId, rank).release(), amount);

        if (!reader.getNextLine()) break;
        isFirst = false;
    }
}

void Inventory::loadEquipmentFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string slot, itemId, rank;
    while (true) {
        bool valid = reader.getNextItem(slot);
        valid &= reader.getNextItem(itemId);
        if (!valid || itemId != "NONE") {
            valid &= reader.getNextItem(rank);
            if (!valid) throw ConfigInvalidException(filePath);
            if (slot == "WEAPON") {
                Item* equipment = new Weapon(ItemFactory::createWeapon(itemId, rank));
                equip(equipment);
            } else if (slot == "ARMOR_HEAD") {
                Item* equipment = new Armor(ItemFactory::createArmor(itemId, rank));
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

        if (!reader.getNextLine()) break;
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

bool Inventory::checkExistAny(Item* item) const {
    if (item == nullptr) return false;
    if (backpack.empty()) return false;
    for (const auto& pair : backpack) {
        if (pair.first->getId() == item->getId() && pair.first->getRarity() == item->getRarity()) {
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
        if (slot.first != nullptr && slot.first->getId() == item->getId() && slot.first->getRarity() == item->getRarity()) {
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
        if (pair.first != nullptr && pair.first->getId() == item->getId()&& pair.first->getRarity() == item->getRarity()) {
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
        if (weapon != nullptr) {
            unequip(weapon); // Jika sudah ada senjata, unequip dulu
        }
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
        if (armorItem->getArmorType() == "Helmet") {
            if (headArmor != nullptr) {
                unequip(headArmor); // Jika sudah ada armor kepala, unequip dulu
            }
            headArmor = armorItem;
            std::cout << "Equipped " << item->getName() << " as head armor.\n";
        } else if (armorItem->getArmorType() == "Chestplate") {
            if (chestArmor != nullptr) {
                unequip(chestArmor); // Jika sudah ada armor tubuh, unequip dulu
            }
            chestArmor = armorItem;
            std::cout << "Equipped " << item->getName() << " as chest armor.\n";
        } else if (armorItem->getArmorType() == "Legging") {
            if (legArmor != nullptr) {
                unequip(legArmor); // Jika sudah ada armor kaki, unequip dulu
            }
            legArmor = armorItem;
            std::cout << "Equipped " << item->getName() << " as leg armor.\n";
        }
    } else if (dynamic_cast<Pendant*>(item)) {
        if (pendant != nullptr) {
            unequip(pendant); // Jika sudah ada pendant, unequip dulu
        }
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

    for (int i = 0; i < cols; i++) {
        std::cout << std::setw(cellWidth+1) << i<<std::left;
    }
    std::cout << "\n";

    for (int row = 0; row < rows; row++) {
        std::cout << "   +";
        for (int col = 0; col < cols; ++col)
            std::cout << std::string(cellWidth, '-') << "+";
        std::cout << "\n";

        std::cout << std::setw(2) << (row) << " |";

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

    std::cout << "Helmet         : ";
    if (headArmor) std::cout << headArmor->getName();
    else std::cout << "-";
    std::cout << "\n";

    std::cout << "Chestplate     : ";
    if (chestArmor) std::cout << chestArmor->getName();
    else std::cout << "-";
    std::cout << "\n";

    std::cout << "Leggings       : ";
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
Item* Inventory::searchItem(const std::string& itemID, string rarity) const {
    for (const auto& pair : backpack) {
        if (pair.first != nullptr && pair.first->getId() == itemID && pair.first->getRarity() == rarity) {
            return pair.first;
        }
    }
    return nullptr;
}
void Inventory::getItemInfo(const std::string& itemID) const {
    for (const auto& pair : backpack) {
        if (pair.first != nullptr && pair.first->getId() == itemID) {
            cout << "Item ID: " << pair.first->getId() << "\n";
            cout << "Name: " << pair.first->getName() << "\n";
            cout << "Rarity: " << pair.first->getRarity() << "\n";
            return;
        }
    }
    throw InventoryItemNotFoundException(itemID);
}
Item* Inventory::getItemFromRowCol(int row, int col) const {
    if (row < 0 || row >= 4 || col < 0 || col >= 8) {
        return nullptr; // Invalid row or column
    }
    return backpack[row * 8 + col].first;
}
Item* Inventory::getUnequippedItemFromEquipment(string equipmentType) const {
    if (equipmentType == "Weapon") {
        return weapon;
    } else if (equipmentType == "Armor") {
        return headArmor;
    } else if (equipmentType == "Leg") {
        return legArmor;
    } else if (equipmentType == "Chest") {
        return chestArmor;
    } 
    else if (equipmentType == "Pendant") {
        return pendant;
    }
    return nullptr;
}
int Inventory::getItemAmount(int row, int col) const {
    if (row < 0 || row >= 4 || col < 0 || col >= 8) {
        throw InventoryException("Invalid row or column index.");
    }
    return backpack[row * 8 + col].second;
}
