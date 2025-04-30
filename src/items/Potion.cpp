#include "../../include/items/Potion.hpp"

Potion::Potion(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect*>& effects)
    : Item(id, name, rarity, effects) {
    this->setPerishable(true);
}
    
// Item object copying
Potion::Potion(const Potion& other) : Item(other) {}
Potion& Potion::operator=(const Potion& other) {
    if (this != &other) {
        this->itemID = other.itemID;
        this->name = other.name;
        this->rarity = other.rarity;
        this->effects = other.effects;
        this->perishable = other.perishable;
    }
    return *this;
}

Potion::~Potion() {}

std::string Potion::getType() const { return "Potion"; }

// Potion usage
const std::vector<Effect*>& Potion::usePotion() {
    this->durability = 0;
    return this->effects;
}

void Potion::use() {}