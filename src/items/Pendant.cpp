#include "../../include/Pendant.hpp"

Pendant::Pendant(int id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects)
    : Item(id, name, rarity, effects) {}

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
