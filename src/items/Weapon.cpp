#include "../../include/items/Weapon.hpp"

Weapon::Weapon(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect*>& effects, int base_damage, int bonus_damage)
    : Item(id, name, rarity, effects), base_damage(base_damage), bonus_damage(bonus_damage) {
    this->setPerishable(true);
}
    
// Item object copying
Weapon::Weapon(const Weapon& other) : Item(other), base_damage(other.base_damage), bonus_damage(other.bonus_damage) {}
Weapon& Weapon::operator=(const Weapon& other) {
    if (this != &other) {
        this->itemID = other.itemID;
        this->name = other.name;
        this->rarity = other.rarity;
        this->effects = other.effects;
        this->perishable = other.perishable;
        this->base_damage = other.base_damage;
        this->bonus_damage = other.bonus_damage;
    }
    return *this;
}

Weapon::~Weapon() {}

// Getters
std::string Weapon::getType() const { return "Weapon"; }
int Weapon::getBaseDamage() const { return this->rarityScaling() * this->base_damage; }
int Weapon::getBonusDamage() const { return this->rarityScaling() * this->bonus_damage; }

// Setters
void Weapon::setBaseDamage(int base_damage) { this->base_damage = base_damage; }
void Weapon::setBonusDamage(int bonus_damage) { this->bonus_damage = bonus_damage; }

void Weapon::use() {
    erodeDurability(1);
}