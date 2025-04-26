#include "../../include/unit/character/fighter.hpp"
#include "../../include/unit/character/character.hpp"
#include "../../include/unit/unit.hpp"
#include "../../include/unit/attribute.hpp"
#include "../../include/unit/stats.hpp"

Fighter::Fighter() : Character() {
    this->blockChance = 10;
}

Fighter::Fighter(string name, string type, int level, int currentHealth, int currentMana, int maxHealth, int maxMana, int healthRegen,
                 int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill> skills, vector<Effect> activeEffects,
                 int exp, int mastery, int gold, Inventory *inventory, float blockChance) : 
                 Character(name, type, level, currentHealth, currentMana, maxHealth,
                           maxMana, healthRegen, manaRegen, attackDamage, defense,
                           str, dex, intel, skills, activeEffects,
                           exp, mastery, gold, inventory) {
    this->blockChance = blockChance;
}

float Fighter::getBlockChance() {
    return this->blockChance;
}

bool Fighter::blockAttack() {
    srand(time(0));
    float randomChance = static_cast<float>(rand()) / RAND_MAX * 100.0f;
    return randomChance <= this->blockChance;
}

void Fighter::takeDamage(int enemyDamage) {
    if (this->blockAttack()) {
        return;
    } 
    this->currentHealth -= calculateDamage(enemyDamage, this->defense.calculateValue());
}

void Fighter::useSkill(Skill skill) {
}

void Fighter::levelUp() {
}

void Fighter::display() {
    cout << "Fighter NIH BOSS" << endl;
    cout << "Nama : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Block Chance : " << this->blockChance << "%" << endl;
}