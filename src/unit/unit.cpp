#include "../../include/unit/unit.hpp"
#include "../../include/unit/attribute.hpp"
#include "../../include/unit/stats.hpp"
#include "../../include/skill/Skill.hpp"
#include "../../include/effect/Effect.hpp"

Unit::Unit() {
    this->name = "";
    this->type = "";
    this->level = 1;
    this->currentHealth = 100;
    this->currentMana = 40;
    this->maxHealth = Attribute<int>(100);
    this->maxMana = Attribute<int>(40);
    this->healthRegen = Attribute<int>(5);
    this->manaRegen = Attribute<int>(2);
    this->stats = Stats(10,10,10);
    this->attackDamage = (stats.getStrength().calculateValue()) + (stats.getAgility().calculateValue()) + (stats.getIntelligence().calculateValue());
    this->defense = Attribute<float>(20);
}

Unit::Unit(string name, string type, int level, int maxHealth, int maxMana, int healthRegen,
    int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects)
{
    this->name = name;
    this->type = type;
    this->level = level;
    this->maxHealth = Attribute<int>(maxHealth);
    this->maxMana = Attribute<int>(maxMana);
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
    this->healthRegen = Attribute<int>(healthRegen);
    this->manaRegen = Attribute<int>(manaRegen);
    this->attackDamage = Attribute<int>(5*str);
    this->defense = Attribute<float>(defense);
    this->stats = Stats(str, dex, intel);
    for (auto it = skills.begin(); it != skills.end(); ++it)
    {
        this->skills.push_back(*it);
    }
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it)
    {
        this->activeEffects.push_back(*it);
    }
}

Unit::Unit(const Unit& other) {
    this->name = other.name;
    this->type = other.type;
    this->level = other.level;
    this->currentHealth = other.currentHealth;
    this->currentMana = other.currentMana;
    this->maxHealth = other.maxHealth;
    this->maxMana = other.maxMana;
    this->healthRegen = other.healthRegen;
    this->manaRegen = other.manaRegen;
    this->attackDamage = other.attackDamage;
    this->defense = other.defense;
    this->stats = other.stats;
    for (auto it = other.skills.begin(); it != other.skills.end(); ++it)
    {
        this->skills.push_back(*it);
    }
    for (auto it = other.activeEffects.begin(); it != other.activeEffects.end(); ++it)
    {
        this->activeEffects.push_back(*it);
    }
}

Unit::~Unit() {

}

Unit& Unit::operator=(const Unit& other) {
    this->name = other.name;
    this->type = other.type;
    this->level = other.level;
    this->currentHealth = other.currentHealth;
    this->currentMana = other.currentMana;
    this->maxHealth = other.maxHealth;
    this->maxMana = other.maxMana;
    this->healthRegen = other.healthRegen;
    this->manaRegen = other.manaRegen;
    this->attackDamage = other.attackDamage;
    this->defense = other.defense;
    this->stats = other.stats;
    this->skills = other.skills;
    this->activeEffects = other.activeEffects;
    return *this;
}

string Unit::getName() {
    return this->name;
}

void Unit::setName(string newName) {
    this->name = newName;
}

string Unit::getUnitType() {
    return this->type;
}

int Unit::getLevel() {
    return this->level;
}

int Unit::getCurrentHealth() {
    return this->currentHealth;
}

int Unit::getCurrentMana() {
    return this->currentMana;
}

Attribute<int> Unit::getMaxHealth() {
    return this->maxHealth;
}

Attribute<int> Unit::getHealthRegen() {
    return this->healthRegen;
}

Attribute<int> Unit::getMaxMana() {
    return this->maxMana;
}

Attribute<int> Unit::getManaRegen() {
    return this->manaRegen;
}

Attribute<float> Unit::getDefense() {
    return this->defense;
}

Attribute<int> Unit::getattackDamage()  {
    return this->attackDamage;
}

vector<Skill*> Unit::getSkills() {
    return this->skills;
}

Stats Unit::getStats() {
    return this->stats;
}

void Unit::attack(Unit& enemy) {
    int damage = calculateDamage(this->getattackDamage().calculateValue(), enemy.getDefense().calculateValue());
    enemy.takeDamage(damage);
}

void Unit::takeDamage(int enemyDamage) {
    int damageTaken = calculateDamage(enemyDamage, this->defense.calculateValue());
    this->currentHealth -= damageTaken; 
}

int Unit::calculateDamage(int attackDamage, float defense) {
    float k = 10;
    return (int) attackDamage * (1.0 / (1.0 + (defense / k)));
}

void Unit::heal(int healValue) {
    if (this->currentHealth + healValue > this->maxHealth.calculateValue())
    {
        this->currentHealth = this->maxHealth.calculateValue();
        return;
    }
    this->currentHealth += healValue;
}

void Unit::restoreMana(int manaValue) {
    if (this->currentMana + manaValue > this->maxMana.calculateValue())
    {
        this->currentHealth = this->maxMana.calculateValue();
        return;
    }
    this->currentMana += manaValue;
}

void Unit::useSkill(Skill* usedSkill, Unit& target) {
    usedSkill->use(*this, target);
}

void Unit::addSkill(Skill* newSkill) {
    this->skills.push_back(newSkill);
}

void Unit::removeSkill(Skill* deleteSkill) {
    for (auto it = skills.begin(); it != skills.end(); ++it) {
        if ((*it)->getId() == deleteSkill->getId()) {
            skills.erase(it);
            return;
        }
    }
}

void Unit::addEffect(Effect* newEffect) {
    this->activeEffects.push_back(newEffect);
}

void Unit::removeEffect(Effect* deleteEffect) {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        if ((*it)->getId() == deleteEffect->getId() && (*it)->getLevel() == deleteEffect->getLevel()) {
            activeEffects.erase(it);
            return;
        }
    }
}

void Unit::nextTurn() {
    this->heal(this->healthRegen.calculateValue());
    this->restoreMana(this->manaRegen.calculateValue());
}

void Unit::reset() {
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
}

void Unit::display() {
    cout << "Name: " << this->name << endl;
    cout << "Type: " << this->type << endl;
    cout << "Level: " << this->level << endl;
    cout << "Current Health: " << this->currentHealth << endl;
    cout << "Current Mana: " << this->currentMana << endl;
    cout << "Max Health: " << this->maxHealth.calculateValue() << endl;
    cout << "Max Mana: " << this->maxMana.calculateValue() << endl;
    cout << "Health Regen: " << this->healthRegen.calculateValue() << endl;
    cout << "Mana Regen: " << this->manaRegen.calculateValue() << endl;
    cout << "Attack Damage: " << this->attackDamage.calculateValue() << endl;
    cout << "Defense: " << this->defense.calculateValue() << endl;
}