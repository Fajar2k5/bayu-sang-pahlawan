#include "../../../include/unit/mob/basicmob.hpp"
#include "../../../include/unit/mob/mob.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

BasicMob::BasicMob() : Mob() {
    this->mobType = "Basic";
    this->currentHealth /= 2;
    this->currentMana /= 2;
    this->maxHealth = Attribute<int>(50);
    this->maxMana = Attribute<int>(20);
    this->healthRegen = Attribute<int>(1);
    this->manaRegen = Attribute<int>(1);
    this->defense = Attribute<float>(10);
    this->stats = Stats(5, 5, 5);
    this->attackDamage = Attribute<int>(stats.getStrength().calculateValue() + stats.getAgility().calculateValue() + stats.getIntelligence().calculateValue());
}

BasicMob::BasicMob(std::string name, int level, int maxHealth, int maxMana, int healthRegen,
    int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills,
    char rank, int healValue, int expDrop) : Mob(name, level, maxHealth, maxMana, healthRegen,
    manaRegen, attackDamage, defense, str, dex, intel, skills, rank, healValue, expDrop) {
}

BasicMob::~BasicMob() {
}

BasicMob::BasicMob(const BasicMob& other) : Mob(other) {
    this->mobType = other.mobType;
}

string BasicMob::getMobType() {
    return "Basic";
}

void BasicMob::decideMove(Unit& enemy) {
    if (skills.empty()) {
        attack(enemy);
        return;
    }

    double randomChance = getRandomDouble();

    if (randomChance <= 5) {
        this->heal((int) (this->healValue * this->getStats().getIntelligence().calculateValue())/4);
        return;
    }

    double totalChance = 0.0;
    for (double chance : skillChance) {
        totalChance += chance;
    }

    double cumulative = 0.0;
    for (size_t i = 0; i < skills.size(); ++i) {
        cumulative += skillChance[i] / totalChance * 100.0; 
        if (randomChance <= cumulative) {
            skills[i]->use(*this, enemy);
            BattleLogs::addLog(this->getName() + " used " + skills[i]->getName() + "\non" + enemy.getName());
            return;
        }
    }

    attack(enemy);
}

void BasicMob::display() {
    Unit::display();
    cout << "Basic Mob" << endl;
    cout << "Name : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Mob Type : " << this->mobType << endl;
}

BasicMob* BasicMob::clone() const {
    return new BasicMob(*this);
}
