#include "../../../include/unit/mob/mob.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

Mob::Mob() : Unit() {
    this->mobType = "";
    this->rank = 'N';
    this->healValue = 0;
    this->expDrop = 0;
}

Mob::Mob(string name, int level, int maxHealth, int maxMana, int healthRegen,
     int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills,
     char rank, int healValue, int expDrop) : 
     Unit(name, level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage,
        defense, str, dex, intel, skills) {
    this->mobType = mobType;
    this->rank = rank;
    this->healValue = healValue;
    this->expDrop = expDrop;
}

Mob::~Mob() {
}

Mob::Mob(const Mob& other) : Unit(other) {
    this->mobType = other.mobType;
    this->rank = other.rank;
    this->healValue = other.healValue;
    this->expDrop = other.expDrop;
    this->skills = other.skills;
    this->skillChance = other.skillChance;
    this->lootChance = other.lootChance;
}

string Mob::getUnitType() {
    return "Mob";
}

char Mob::getRank() {
    return this->rank;
}

void Mob::setRank(char newRank) {
    this->rank = newRank;
}

int Mob::getHealValue() {
    return this->healValue;
}

void Mob::setHealValue(int newHealValue) {
    this->healValue = newHealValue;
}

int Mob::getExpDrop() {
    return this->expDrop;
}

void Mob::setExpDrop(int newExpDrop) {
    this->expDrop = newExpDrop;
}

void Mob::addSkill(Skill* newSkill, double chance) {
    this->skills.push_back(newSkill);
    this->skillChance.push_back(chance);
}

vector<pair<string, double> > Mob::getLootChance() {
    return this->lootChance;
}

void Mob::addLoot(string item, double chance) {
    this->lootChance.push_back(make_pair(item, chance));
}

void Mob::dropLoot(Inventory& inventory) {
    for (pair<string, double> item : this->lootChance) {
        if (this->getRandomDouble() < item.second) {
            shared_ptr<Item> newItem = move(ItemFactory::createItem(item.first, to_string(rank)));
            if (!inventory.checkFit(newItem.get(), 1)) continue;
            inventory.add(newItem.get(), 1);
            BattleLogs::addLog(this->getName() + " dropped " + newItem->getName());
        }
    }
}

void Mob::levelUp(int level) {
    this->level += level;
    this->maxHealth.addBase(level*5);
    this->maxMana.addBase(level*2);
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
    this->defense.addBase(level*3);
    this->stats.getStrength().addBase(level*1);
    this->stats.getAgility().addBase(level*1);
    this->stats.getIntelligence().addBase(level*1);
    this->expDrop *= 1.05;
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + this->stats.getIntelligence().calculateValue());
}

double Mob::getRandomDouble() {
    return (static_cast<double>(rand()) / RAND_MAX) * 100.0;
}