#include "../../../include/unit/mob/basicmob.hpp"
#include "../../../include/unit/mob/mob.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

BasicMob::BasicMob() : Mob() {
    this->mobType = "Basic";
}

BasicMob::BasicMob(std::string name, std::string type, int level, int maxHealth, int maxMana, int healthRegen,
    int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
    string mobType, char rank, int healValue, int expDrop) : Mob(name, type, level, maxHealth, maxMana, healthRegen,
    manaRegen, attackDamage, defense, str, dex, intel, skills, activeEffects, mobType, rank, healValue, expDrop) {
}

BasicMob::~BasicMob() {
}

BasicMob::BasicMob(const BasicMob& other) : Mob(other) {
    this->mobType = other.mobType;
}

void BasicMob::decideMove(Unit& enemy) {
    if (skills.empty()) {
        attack(enemy);
        return;
    }

    double randomChance = getRandomDouble();

    double totalChance = 0.0;
    for (double chance : skillChance) {
        totalChance += chance;
    }

    double cumulative = 0.0;
    for (size_t i = 0; i < skills.size(); ++i) {
        cumulative += skillChance[i] / totalChance * 100.0; 
        if (randomChance <= cumulative) {
            skills[i]->use(*this, enemy);
            return;
        }
    }

    attack(enemy);
}

void BasicMob::display() {
    cout << "Basic Mob" << endl;
    cout << "Name : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Mob Type : " << this->mobType << endl;
}
BasicMob* BasicMob::clone() const {
    return new BasicMob(*this);
}
