#include "../../include/unit/mob/mob.hpp"
#include "../../include/unit/unit.hpp"
#include "../../include/unit/attribute.hpp"
#include "../../include/unit/stats.hpp"

Mob::Mob() : Unit() {
    this->mobType = "";
    this->rank = 'N';
    this->healValue = 0;
    this->expDrop = 0;
}

Mob::Mob(string name, string type, int level, int currentHealth, int currentMana, int maxHealth, int maxMana, int healthRegen,
     int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill> skills, vector<Effect> activeEffects,
     string mobType, char rank, int healValue, int expDrop) : 
     Unit(name, type, level, currentHealth, currentMana, maxHealth,
          maxMana, healthRegen, manaRegen, attackDamage, defense,
          str, dex, intel, skills, activeEffects) {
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
}

string Mob::getMobType() {
    return this->mobType;
}

char Mob::getRank() {
    return this->rank;
}

int Mob::getHealValue() {
    return this->healValue;
}

int Mob::getExpDrop() {
    return this->expDrop;
}

vector<pair<string, double> > Mob::getLootChance() {
    return this->lootChance;
}

void Mob::decideMove() {
}