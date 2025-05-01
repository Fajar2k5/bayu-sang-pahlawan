#include "../../include/shop/Shop.hpp"
#include "../../include/config/ConfigExceptions.hpp"
#include <cstdlib>
#include <ctime>
#include <algorithm>

Shop::Shop() {
}

const std::map<Item*, int>& Shop::getWeaponStocks() const {
    return weaponStocks;
}

const std::map<Item*, int>& Shop::getArmorStocks() const {
    return armorStocks;
}

const std::map<Item*, int>& Shop::getPotionStocks() const {
    return potionStocks;
}

const std::map<Item*, int>& Shop::getPendantStocks() const {
    return pendantStocks;
}

const std::map<std::string, int>& Shop::getItemPrices() const {
    return itemPrices;
}

void Shop::loadFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string itemId, itemRarity;
    int basePrice, stock;
    while (true) {
        bool valid = reader.getNextItem(itemId);
        valid &= reader.getNextItem(itemRarity);
        valid &= reader.getNextInt(basePrice);
        valid &= reader.getNextInt(stock);

        if (!valid) throw ConfigInvalidException(filePath);
        auto item = ItemFactory::createItem(itemId, itemRarity).release();
        if (item->getType() == "Weapon") {
            weaponStocks[item] = stock;
        } else if (item->getType() == "Armor") {
            armorStocks[item] = stock;
        } else if (item->getType() == "Potion") {
            potionStocks[item] = stock;
        } else if (item->getType() == "Pendant") {
            pendantStocks[item] = stock;
        }
        itemPrices[itemId] = basePrice;

        if (!reader.getNextLine()) break;
    }
}

void Shop::restock() {
    // // for (const auto& pair : Item::itemDatabase){
    //     // Item* item = pair.second;
    //     // to be continued 
    // weaponStocks.clear();
    // armorStocks.clear();
    // potionStocks.clear();
    // pendantStocks.clear();

    // // tes
    // weaponStocks[new Weapon("SWO","Sword", 'C',200)] = 5;
    // weaponStocks[new Weapon("BOW","Bow", 'B',100)] = 3;
    // weaponStocks[new Weapon("DAG","Dagger", 'A',500)] = 2;

    // armorStocks[new Armor("HMT","Helmet", 'C',0,0,{},"Head")] = 65;
    // armorStocks[new Armor("CPT","Chestplate", 'B',0,0,{},"Chest")] = 3;

    // potionStocks[new Potion("HPO","Health Potion", 'C',0)] = 10;
    // potionStocks[new Potion("MPO","Mana Potion", 'C',0)] = 8;

    // pendantStocks[new Pendant("AOS","Amulet of Strength", 'A',0)] = 2;
}


int Shop::calculatePrice(const Item& item) const {
    int basePrice = (itemPrices.find(item.getName()) != itemPrices.end()) ? itemPrices.at(item.getName()) : 100; //default Base price
    std::string rarity = item.getRarity();
    int rarityFactor;
    if (rarity == "D") rarityFactor = 2;
    else if (rarity == "C") rarityFactor = 5;
    else if (rarity == "B") rarityFactor = 10;
    else if (rarity == "A") rarityFactor = 20;
    else if (rarity == "S") rarityFactor = 50;
    else rarityFactor = 1; // Default to common if unknown


    return basePrice * rarityFactor;
}

void Shop::buyItem(Character& player,string itemID, string rarity,Inventory& playerInventory, int amount) {
    Item* item = nullptr;
    for (const auto& pair : weaponStocks) {
        if (pair.first->getId() == itemID && pair.first->getRarity() == rarity) {
            item = pair.first;
            break;
        }
    }
    if (item != nullptr) {
        int price = calculatePrice(*item) * amount;
    }
    else {
        throw InvalidItemException(itemID);
    }

    std::map<Item*, int>* stockMap = nullptr;

    if (dynamic_cast<Weapon*>(item)) stockMap = &weaponStocks;
    else if (dynamic_cast<Armor*>(item)) stockMap = &armorStocks;
    else if (dynamic_cast<Potion*>(item)) stockMap = &potionStocks;
    else if (dynamic_cast<Pendant*>(item)) stockMap = &pendantStocks;

    if (stockMap) {
        auto it = stockMap->find(item);
        if (it != stockMap->end() && it->second >= amount) {
            if (amount > stockMap->at(item)) {
                throw InsufficientStockException(item->getName(), amount);
            }
            (*stockMap)[item] -= amount;
            int price = calculatePrice(*item) * amount;
            if (player.getGold() < price) {
                throw InsufficientGoldException();
            }
            player.removeGold(price);
            playerInventory.add(item, amount);
            std::cout << "Bought " << std::min(amount,64) << "x " << item->getName() << " for " << price << " gold." << std::endl;
        } else {
            std::cout << "Not enough stock for " << item->getName() << "." << std::endl;
        }
    } else {
        std::cout << "Item type not recognized.\n";
    }
}



void Shop::sellItem(Character& player,string itemID, Inventory& playerInventory, int amount) {
    Item* item = nullptr;
    for (const auto& pair : playerInventory.backpack) {
        if (pair.first != nullptr && pair.first->getId() == itemID) {
            item = pair.first;
            break;
        }
    }
    if (item == nullptr) {
        throw InvalidItemException(itemID);
    }
    int price = calculatePrice(*item);
    int sellPrice = static_cast<int>(price * 0.7) * amount;


    // Cek apakah player punya cukup item
    if (!playerInventory.checkExist((item), amount)) {
        std::cout << "You don't have enough of " << item->getName() << " to sell.\n";
        return;
    }
    player.addGold(sellPrice);

    playerInventory.remove((item), amount);
    // add gold di character
    // playerInventory.addGold(sellPrice);
    std::cout << "Sold " << amount << "x " << item->getName() << " for " << sellPrice << " gold." << std::endl;

    // Tambahkan ke stok toko (gausah ditambah cik)
    // if (const Weapon* w = dynamic_cast<const Weapon*>(&item)) {
    //     // Find matching weapon in stockmap
    //     for (auto& [itemPtr, stock] : weaponStocks) {
    //         if (itemPtr->getId() == w->getId()) {
    //             weaponStocks[itemPtr] += amount;
    //             break;
    //         }
    //     }
    // } else if (const Armor* a = dynamic_cast<const Armor*>(&item)) {
    //     for (auto& [itemPtr, stock] : armorStocks) {
    //         if (itemPtr->getId() == a->getId()) {
    //             armorStocks[itemPtr] += amount;
    //             break;
    //         }
    //     }
    // } else if (const Potion* p = dynamic_cast<const Potion*>(&item)) {
    //     for (auto& [itemPtr, stock] : potionStocks) {
    //         if (itemPtr->getId() == p->getId()) {
    //             potionStocks[itemPtr] += amount;
    //             break;
    //         }
    //     }
    // } else if (const Pendant* pd = dynamic_cast<const Pendant*>(&item)) {
    //     for (auto& [itemPtr, stock] : pendantStocks) {
    //         if (itemPtr->getId() == pd->getId()) {
    //             pendantStocks[itemPtr] += amount;
    //             break;
    //         }
    //     }
    // }
}


void Shop::display(const std::string& type) const {
    int boxWidth = 36;
    if (type == "Weapon") {
        for (const auto& [weaponPtr, qty] : weaponStocks) {
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        
            auto printLine = [&](const std::string& label, const std::string& value) {
                std::string content = "| " + label + ": " + value;
                int padding = boxWidth - 1 - content.length(); // 1 untuk '|'
                if (padding < 0) padding = 0;
                std::cout << content << std::string(padding, ' ') << "|\n";
            };
        
            printLine("Name    ", weaponPtr->getName());
            printLine("Item ID ", weaponPtr->getId());
            printLine("Rarity  ",  weaponPtr->getRarity());
            printLine("Price   ", std::to_string(calculatePrice(*weaponPtr)) + " gold");
            printLine("Stock   ", std::to_string(qty));
        
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        }
    } else if (type == "Armor") {
        for (const auto& [armorPtr, qty] : armorStocks) {
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        
            auto printLine = [&](const std::string& label, const std::string& value) {
                std::string content = "| " + label + ": " + value;
                int padding = boxWidth - 1 - content.length(); // 1 untuk '|'
                if (padding < 0) padding = 0;
                std::cout << content << std::string(padding, ' ') << "|\n";
            };
        
            printLine("Name    ", armorPtr->getName());
            printLine("Item ID ", armorPtr->getId());
            printLine("Rarity  ", armorPtr->getRarity());
            printLine("Price   ", std::to_string(calculatePrice(*armorPtr)) + " gold");
            printLine("Stock   ", std::to_string(qty));

        
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        }
    } else if (type == "Potion") {
        for (const auto& [potionPtr, qty] : potionStocks) {
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        
            auto printLine = [&](const std::string& label, const std::string& value) {
                std::string content = "| " + label + ": " + value;
                int padding = boxWidth - 1 - content.length(); // 1 untuk '|'
                if (padding < 0) padding = 0;
                std::cout << content << std::string(padding, ' ') << "|\n";
            };
        
            printLine("Name    ", potionPtr->getName());
            printLine("Item ID ", potionPtr->getId());
            printLine("Rarity  ", potionPtr->getRarity());
            printLine("Price   ", std::to_string(calculatePrice(*potionPtr)) + " gold");
            printLine("Stock   ", std::to_string(qty));
        
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        }
    } else if (type == "Pendant") {
        for (const auto& [pendantPtr, qty] : pendantStocks) {
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        
            auto printLine = [&](const std::string& label, const std::string& value) {
                std::string content = "| " + label + ": " + value;
                int padding = boxWidth - 1 - content.length(); // 1 untuk '|'
                if (padding < 0) padding = 0;
                std::cout << content << std::string(padding, ' ') << "|\n";
            };
        
            printLine("Name    ", pendantPtr->getName());
            printLine("Item ID ", pendantPtr->getId());
            printLine("Rarity  ", pendantPtr->getRarity());
            printLine("Price   ", std::to_string(calculatePrice(*pendantPtr)) + " gold");
            printLine("Stock   ", std::to_string(qty));
        
            std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";
        }
    } else {
        std::cout << "Unknown type!" << std::endl;
    }
}
void Shop::addStock(Item* item, int amount) {
    if (dynamic_cast<Weapon*>(item)) {
        for (auto& [itemPtr, stock] : weaponStocks) {
            if (itemPtr->getId() == item->getId()) {
                weaponStocks[itemPtr] += amount;
                return;
            }
        }
        weaponStocks[item] = amount; 
    } else if (dynamic_cast<Armor*>(item)) {
        for (auto& [itemPtr, stock] : armorStocks) {
            if (itemPtr->getId() == item->getId()) {
                armorStocks[itemPtr] += amount;
                return;
            }
        }
        armorStocks[item] = amount;
    } else if (dynamic_cast<Potion*>(item)) {
        for (auto& [itemPtr, stock] : potionStocks) {
            if (itemPtr->getId() == item->getId()) {
                potionStocks[itemPtr] += amount;
                return;
            }
        }
        potionStocks[item] = amount;
    } else if (dynamic_cast<Pendant*>(item)) {
        for (auto& [itemPtr, stock] : pendantStocks) {
            if (itemPtr->getId() == item->getId()) {
                pendantStocks[itemPtr] += amount;
                return;
            }
        }
        pendantStocks[item] = amount;
    } else {
        std::cout << "Unknown item type!" << std::endl;
    }
}
