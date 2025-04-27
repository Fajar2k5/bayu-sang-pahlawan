#include "../../include/unit/character/berserker.hpp"
#include "../../include/unit/character/character.hpp"
#include "../../include/unit/unit.hpp"
#include "../../include/unit/attribute.hpp"
#include "../../include/unit/stats.hpp"

Berserker::Berserker() : Character() {
    this->baseRageMultiplier = 1.5;
    this->rageMultiplier = 1.5;
}

Berserker::Berserker(string name, string type, int level, int currentHealth, int currentMana, int maxHealth, int maxMana, int healthRegen,
                     int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill> skills, vector<Effect> activeEffects,
                     int exp, int mastery, int gold, Inventory *inventory) : Character(name, type, level, currentHealth, currentMana, maxHealth,
                                                                                                          maxMana, healthRegen, manaRegen, attackDamage, defense,
                                                                                                          str, dex, intel, skills, activeEffects,
                                                                                                          exp, mastery, gold, inventory) {
    this->baseRageMultiplier = 1.5;
    this->rageMultiplier = 1.5;
}

Berserker::~Berserker() {
}

Berserker::Berserker(const Berserker& other) : Character(other) {
    this->rageMultiplier = other.rageMultiplier;
}

float Berserker::getRageMultiplier() {
    return this->rageMultiplier;
}

int Berserker::calculateDamage(int attackDamage, float defense) {
    float k = 10;
    return (int) attackDamage * (1.0 / (1.0 + (defense / k)));
}

void Berserker::attack(Unit &enemy) {
    int damage = calculateDamage(this->getattackDamage().calculateValue(), enemy.getDefense().calculateValue());
    enemy.takeDamage(damage);
    this->rageMultiplier += 0.05;
}

void Berserker::useSkill(Skill skill, Unit &target) {
    skill.use(*this, target);
    this->rageMultiplier += 0.05;
}

void Berserker::levelUp() {
    this->level++;
    this->maxHealth.addBase(10);
    this->maxMana.addBase(5);
    this->defense.addBase(1);
    this->stats.getStrength().addBase(3);
    this->stats.getAgility().addBase(1);
    this->stats.getIntelligence().addBase(1);
    this->attackDamage = Attribute<int>(5 * this->stats.getStrength().calculateValue());
}

void Berserker::rage() {
    this->maxHealth.addMultiplier("Rage", this->rageMultiplier);
    this->currentHealth = this->maxHealth.calculateValue();
    this->maxMana.addMultiplier("Rage", this->rageMultiplier);
    this->currentMana = this->maxMana.calculateValue();
    this->attackDamage.addMultiplier("Rage", this->rageMultiplier);
    this->defense.addMultiplier("Rage", this->rageMultiplier);
}

void Berserker::reset() {
    this->maxHealth.removeMultiplier("Rage");
    if (this->currentHealth > this->maxHealth.calculateValue()) this->currentHealth = this->maxHealth.calculateValue();
    this->maxMana.removeMultiplier("Rage");
    if (this->currentMana > this->maxMana.calculateValue()) this->currentMana = this->maxMana.calculateValue();
    this->attackDamage.removeMultiplier("Rage");
    this->defense.removeMultiplier("Rage");
    this->rageMultiplier = this->baseRageMultiplier;
}

void Berserker::display() {
    cout << "Berserker NIH BOSS" << endl;
    cout << "Nama : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Rage Multiplier : " << this->rageMultiplier << endl;
}