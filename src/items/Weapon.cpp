#include "../../include/items/Weapon.hpp"

Weapon::Weapon(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect*>& effects, int baseDamage)
    : Item(id, name, rarity, effects), baseDamage(baseDamage) {
    this->setPerishable(true);
}
    
// Item object copying
Weapon::Weapon(const Weapon& other) : Item(other), baseDamage(other.baseDamage) {}
Weapon& Weapon::operator=(const Weapon& other) {
    if (this != &other) {
        this->itemID = other.itemID;
        this->name = other.name;
        this->rarity = other.rarity;
        this->effects = other.effects;
        this->perishable = other.perishable;
        this->baseDamage = other.baseDamage;
    }
    return *this;
}

Weapon::~Weapon() {}

// Getters
std::string Weapon::getType() const { return "Weapon"; }
int Weapon::getBaseDamage() const { return this->rarityScaling() * this->baseDamage; }

// Setters
void Weapon::setBaseDamage(int baseDamage) { this->baseDamage = baseDamage; }

void Weapon::use() {
    if (this->isPerishable() && this->getDurability() <= 0) {
        throw BrokenItemException(this->itemID, this->name);
    }
    erodeDurability(1);
}