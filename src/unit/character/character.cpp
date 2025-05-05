#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

Character::Character() : Unit()
{
    this->exp = 0;
    this->mastery = 0;
    this->gold = 0;
    this->inventory = new Inventory();
    this->expToLevelUp = 100;
}

Character::Character(string name, int level, int maxHealth, int maxMana, int healthRegen,
                     int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, 
                     int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp) : Unit(name, level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage,
                                                                                                    defense, str, dex, intel, skills)
{
    this->exp = exp;
    this->mastery = mastery;
    this->gold = gold;
    this->inventory = inventory;
    this->expToLevelUp = expToLevelUp;
}

Character::~Character()
{
    delete inventory;
}

Character::Character(const Character &other) : Unit(other)
{
    this->exp = other.exp;
    this->mastery = other.mastery;
    this->gold = other.gold;
    this->inventory = new Inventory(*other.inventory);
    this->expToLevelUp = other.expToLevelUp;
}

string Character::getUnitType() {
    return "Character";
}

int Character::getExp()
{
    return this->exp;
}

int Character::getMastery()
{
    return this->mastery;
}

int Character::getGold()
{
    return this->gold;
}

Inventory &Character::getInventory()
{
    return *this->inventory;
}

int Character::getExpToLevelUp()
{
    return this->expToLevelUp;
}

void Character::addExp(int expObtained)
{
    if (this->exp + expObtained < 0)
    {
        this->exp = 0;
        return;
    }
    this->exp += expObtained;
}

void Character::addMastery(int masteryObtained)
{
    this->mastery += masteryObtained;
}

void Character::addGold(int goldObtained)
{
    this->gold += goldObtained;
}

void Character::removeGold(int goldRemoved)
{
    if (this->gold - goldRemoved < 0)
    {
        this->gold = 0;
        return;
    }
    this->gold -= goldRemoved;
}

void Character::usePotion(Potion *usedPotion)
{
    usedPotion->usePotion();
    this->inventory->remove(usedPotion, 1);
}

void Character::display()
{
    Unit::display();
    // cout << "Experience: " << this->exp << endl;
    // cout << "Mastery: " << this->mastery << endl;
    // cout << "Gold: " << this->gold << endl;
    // this->inventory->displayEquipment();
}
void Character::removeExp(int expRemoved)
{
    if (this->exp - expRemoved < 0)
    {
        this->exp = 0;
        return;
    }
    this->exp -= expRemoved;
}

void Character::viewCharStats() {
    Unit::viewCharStats();
    cout << "===============[ EXPERIENCE & GOLD ]================" << endl;
    cout << "Exp            : " << this->exp << "/" << this->expToLevelUp << endl;
    cout << "Mastery        : " << this->mastery << endl;
    cout << "Gold           : " << this->gold << endl;
}