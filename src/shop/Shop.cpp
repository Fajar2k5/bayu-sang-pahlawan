#include "../../include/shop/Shop.hpp"
#include <cstdlib>
#include <ctime>
#include <algorithm>

Shop::Shop() {
}
Shop::~Shop() {
    for (auto& pair : weaponStocks) {
        delete pair.first;
    }
    for (auto& pair : armorStocks) {
        delete pair.first;
    }
    for (auto& pair : potionStocks) {
        delete pair.first;
    }
    for (auto& pair : pendantStocks) {
        delete pair.first;
    }
    weaponStocks.clear();
    armorStocks.clear();
    potionStocks.clear();
    pendantStocks.clear();
    itemPrices.clear();
    rarityPriceFactors.clear();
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

void Shop::saveToFile(const std::string& filePath) {
    FileWriter writer(filePath);
    
    bool isFirst=true;
    for (const std::map<Item*, int>& stocks : {weaponStocks, armorStocks, potionStocks, pendantStocks}) {
        for (const auto& pair : stocks) {
            if (!isFirst) {
                writer.endLine();
            } else {
                isFirst = false;
            }
            writer.writeItem(pair.first->getId());
            writer.writeItem(pair.first->getRarity());
            writer.writeInt(itemPrices[pair.first->getId()]);
            writer.writeInt(pair.second);
        }
    }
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
    resetShop();
    loadFromFile("data/shop.txt");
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
int Shop::calculateStats(int baseStat, string rarity) const {
    int rarityFactor = 1;
    if (rarity == "D") rarityFactor = 1.2;
    else if (rarity == "C") rarityFactor = 1.5;
    else if (rarity == "B") rarityFactor = 2;
    else if (rarity == "A") rarityFactor = 3;
    else if (rarity == "S") rarityFactor = 6;

    return baseStat * rarityFactor;
}

void Shop::buyItem(Character& player,string itemID, string rarity,Inventory& playerInventory, int amount) {
    Item* item = nullptr;
    for (const auto& pair : weaponStocks) {
        if (pair.first->getId() == itemID && pair.first->getRarity() == rarity) {
            item = pair.first;
            break;
        }
    }
    if (item == nullptr) {
        for (const auto& pair : armorStocks) {
            if (pair.first->getId() == itemID && pair.first->getRarity() == rarity) {
                item = pair.first;
                break;
            }
        }
    }
    if (item == nullptr) {
        for (const auto& pair : potionStocks) {
            if (pair.first->getId() == itemID && pair.first->getRarity() == rarity) {
                item = pair.first;
                break;
            }
        }
    }
    if (item == nullptr) {
        for (const auto& pair : pendantStocks) {
            if (pair.first->getId() == itemID && pair.first->getRarity() == rarity) {
                item = pair.first;
                break;
            }
        }
    }
    if (item != nullptr) {
        int price = calculatePrice(*item) * amount;
    }
    else {
        std::cout << "masuk sini\n";
        throw InvalidItemException("Item not found in shop.");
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
            int price = calculatePrice(*item) * amount;
            if (player.getGold() < price) {
                throw InsufficientGoldException();
            }
            (*stockMap)[item] -= amount;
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
        throw InvalidItemException("Item not found in inventory.");
    }
    int price = calculatePrice(*item);
    int sellPrice = static_cast<int>(price * 0.7) * amount;


    // Cek apakah player punya cukup item
    if (!playerInventory.checkExist((item), amount)) {
        throw InsufficientStockException(item->getName(), amount);
    }
    player.addGold(sellPrice);

    playerInventory.remove((item), amount);
    // add gold di character
    // playerInventory.addGold(sellPrice);
    std::cout << "Sold " << amount << "x " << item->getName() << " for " << sellPrice << " gold." << std::endl;

   
}


void Shop::display(const std::string& type) const {
    int boxWidth = 36;
    int index = 1;

    auto printItemBox = [&](Item* item, const std::vector<std::pair<std::string, std::string>>& attributes, int stock) {
        // Tampilkan nomor di tengah atas
        std::string numberTag = "[" + std::to_string(index) + "]";
        int totalPadding = boxWidth - numberTag.size();
        int leftPadding = totalPadding / 2;
        int rightPadding = totalPadding - leftPadding;
        std::cout << std::string(leftPadding, ' ') << numberTag << std::string(rightPadding, ' ') << "\n";

        // Garis atas box
        std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";

        auto printLine = [&](const std::string& label, const std::string& value) {
            std::string content = "| " + label + ": " + value;
            int padding = boxWidth - 1 - content.length(); // 1 untuk '|'
            if (padding < 0) padding = 0;
            std::cout << content << std::string(padding, ' ') << "|\n";
        };

        // Isi box
        for (const auto& [label, value] : attributes) {
            printLine(label, value);
        }

        printLine("Stock", std::to_string(stock));
        std::cout << "+" << std::string(boxWidth - 2, '-') << "+\n";

        index++;
    };

    if (type == "Weapon") {
        for (const auto& [weaponPtr, qty] : weaponStocks) {
            Weapon* weapon = dynamic_cast<Weapon*>(weaponPtr);
            std::vector<std::pair<std::string, std::string>> attrs = {
                {"Name   ", weaponPtr->getName()},
                {"Item ID", weaponPtr->getId()},
                {"Rarity ", weaponPtr->getRarity()},
                {"Damage ", std::to_string(calculateStats(weapon->getBaseDamage(), weaponPtr->getRarity()))},
                {"Price  ", std::to_string(calculatePrice(*weaponPtr)) + " gold"}
            };
            printItemBox(weaponPtr, attrs, qty);
        }
    } else if (type == "Armor") {
        for (const auto& [armorPtr, qty] : armorStocks) {
            Armor* armor = dynamic_cast<Armor*>(armorPtr);
            std::vector<std::pair<std::string, std::string>> attrs = {
                {"Name   ", armorPtr->getName()},
                {"Item ID", armorPtr->getId()},
                {"Rarity ", armorPtr->getRarity()},
                {"Defense", std::to_string(calculateStats(armor->getBaseDefense(), armorPtr->getRarity()))},
                {"Price  ", std::to_string(calculatePrice(*armorPtr)) + " gold"}
            };
            printItemBox(armorPtr, attrs, qty);
        }
    } else if (type == "Potion") {
        for (const auto& [potionPtr, qty] : potionStocks) {
            std::vector<std::pair<std::string, std::string>> attrs = {
                {"Name   ", potionPtr->getName()},
                {"Item ID", potionPtr->getId()},
                {"Rarity ", potionPtr->getRarity()},
                {"Price  ", std::to_string(calculatePrice(*potionPtr)) + " gold"}
            };
            printItemBox(potionPtr, attrs, qty);
        }
    } else if (type == "Pendant") {
        for (const auto& [pendantPtr, qty] : pendantStocks) {
            std::vector<std::pair<std::string, std::string>> attrs = {
                {"Name   ", pendantPtr->getName()},
                {"Item ID", pendantPtr->getId()},
                {"Rarity ", pendantPtr->getRarity()},
                {"Price  ", std::to_string(calculatePrice(*pendantPtr)) + " gold"}
            };
            printItemBox(pendantPtr, attrs, qty);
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
void Shop::resetShop() {
    for (auto& pair : weaponStocks) {
        delete pair.first;
    }
    for (auto& pair : armorStocks) {
        delete pair.first;
    }
    for (auto& pair : potionStocks) {
        delete pair.first;
    }
    for (auto& pair : pendantStocks) {
        delete pair.first;
    }
    weaponStocks.clear();
    armorStocks.clear();
    potionStocks.clear();
    pendantStocks.clear();
}
