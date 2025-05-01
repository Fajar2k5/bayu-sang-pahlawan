#include "../../include/items/Armor.hpp"

Armor::Armor(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect*>& effects, const std::string& armorType, int base_defense)
    : Item(id, name, rarity, effects), armorType(armorType), base_defense(base_defense) {
    this->setPerishable(true);
}

// Item object copying
Armor::Armor(const Armor& other) : Item(other) {
    this->armorType = other.armorType;
    this->base_defense = other.base_defense;
    this->perishable = other.perishable;
    this->durability = other.durability;
}
Armor& Armor::operator=(const Armor& other) {
    if (this != &other) {
        this->itemID = other.itemID;
        this->name = other.name;
        this->rarity = other.rarity;
        this->effects = other.effects;
        this->perishable = other.perishable;
        this->durability = other.durability;
        this->base_defense = other.base_defense;
        this->armorType = other.armorType;
    }
    return *this;
}

Armor::~Armor() {}

// Getters
std::string Armor::getType() const { return "Armor"; }
int Armor::getBaseDefense() const { return this->rarityScaling() * this->base_defense; }
const std::string& Armor::getArmorType() const { return this->armorType; }

// Setters
void Armor::setBaseDefense(int base_defense) { this->base_defense = base_defense; }


void Armor::use() {
    this->erodeDurability(1);
}