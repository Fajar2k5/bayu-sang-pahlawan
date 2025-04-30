#include "../../include/items/Pendant.hpp"

Pendant::Pendant(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect*>& effects)
    : Item(id, name, rarity, effects) {
    this->setPerishable(false);
}

// Item object copying
Pendant::Pendant(const Pendant& other) : Item(other) {}
Pendant& Pendant::operator=(const Pendant& other) {
    if (this != &other) {
        this->itemID = other.itemID;
        this->name = other.name;
        this->rarity = other.rarity;
        this->effects = other.effects;
        this->perishable = other.perishable;
    }
    return *this;
}

Pendant::~Pendant() {}

std::string Pendant::getType() const { return "Pendant"; }

void Pendant::use() {}
