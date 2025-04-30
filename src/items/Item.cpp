#include <iostream>
#include "../../include/items/Item.hpp"

// Data from config files. 
Item::Item(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect*>& effects)
    : itemID(id), name(name), effects(effects) {
    setRarity(rarity);
    this->perishable = false; // Default value
}

// Item object copying
Item::Item(const Item& other) {
    this->itemID = other.itemID;
    this->name = other.name;
    this->rarity = other.rarity;
    this->effects = other.effects;
    this->perishable = other.perishable;
}
Item& Item::operator=(const Item& other) {
    if (this != &other) {
        this->itemID = other.itemID;
        this->name = other.name;
        this->rarity = other.rarity;
        this->effects = other.effects;
        this->perishable = other.perishable;
    }
    return *this;
}

Item::~Item() {
    // std::cout << "Item destructor called for " << this->name << std::endl;
}

bool Item::operator==(const Item& other) const {
    return this->getId()==other.getId() && (!this->isPerishable() && !other.isPerishable()) && this->getRarity()==other.getRarity();
}

// Getter
const std::string& Item::getId() const { return this->itemID; }
const std::string& Item::getName() const { return this->name; }
const std::string& Item::getRarity() const { return this->rarity; }
const std::vector<Effect*>& Item::getEffects() const { return this->effects; }

// Setters
void Item::setRarity(const std::string& rarity) {
    this->rarity = rarity;
    renewDurability();
}
void Item::setPerishable(bool perishable) { this->perishable = perishable; }

// Rarity scales item stats
double Item::rarityScaling() const {
    if (this->rarity == "E") return 1.0;
    if (this->rarity == "D") return 1.2;
    if (this->rarity == "C") return 1.5;
    if (this->rarity == "B") return 2.0;
    if (this->rarity == "A") return 3.0;
    if (this->rarity == "S") return 6.0;
    return 1.0;
}

// Item usage
bool Item::isPerishable() const { return this->perishable; }
int Item::getDurability() const { return this->durability; }
void Item::renewDurability() {
    int base_durability = 60;
    this->durability = base_durability * this->rarityScaling();
}
void Item::erodeDurability(int amount) {
    if (isPerishable()) {
        this->durability -= amount;
    }
}