#include "../../include/Potion.hpp"

Potion::Potion(int id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects)
    : Item(id, name, rarity, effects) {}
    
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

// Potion usage
const std::vector<Effect>& Potion::usePotion() {
    this->setPerishable(true);
    return this->getEffects();
} 