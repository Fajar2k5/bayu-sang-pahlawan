#include "../../../include/unit/character/berserker.hpp"
#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

SkillTree Berserker::skillTree;

Berserker::Berserker() : Character() {
    this->baseRageMultiplier = 1.5;
    this->rageMultiplier = 1.5;
}

Berserker::Berserker(string name, int level,  int maxHealth, int maxMana, int healthRegen,
                     int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
                                     int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp)
                    : Character(name, level, maxHealth, maxMana, healthRegen, manaRegen, 0, defense,
                                str, dex, intel, skills,  exp, mastery, gold, inventory, expToLevelUp) {
    this->baseRageMultiplier = 1.5;
    this->rageMultiplier = 1.5;
    this->attackDamage = Attribute<int>(1.2 * this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + this->stats.getIntelligence().calculateValue());
}

Berserker::~Berserker() {
}

Berserker::Berserker(const Berserker& other) : Character(other) {
    this->rageMultiplier = other.rageMultiplier;
}

string Berserker::getCharacterType() {
    return "Berserker";
}

SkillTree Berserker::getSkillTree() {
    return Berserker::skillTree;
}

void Berserker::setSkillTree(SkillTree skillTree) {
    Berserker::skillTree = skillTree;
}

float Berserker::getRageMultiplier() {
    return this->rageMultiplier;
}

void Berserker::attack(Unit &enemy) {
    int damage = this->getattackDamage().calculateValue();
    BattleLogs::addLog(this->getName() + " dealt\n" + to_string(damage) + " damage\n" + "to " + enemy.getName());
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
    this->defense.addBase(5);
    this->stats.getStrength().addBase(4);
    this->stats.getAgility().addBase(2);
    this->stats.getIntelligence().addBase(2);
    this->attackDamage = Attribute<int>(1.2 * this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + this->stats.getIntelligence().calculateValue());
    this->exp -= this->expToLevelUp;
    this->expToLevelUp = this->expToLevelUp * 1.1;
    this->mastery = ((int) level / 3) + 1; 
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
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
    cout << "        Berserker" << endl;
    Character::display();
}

void Berserker::viewCharStats() {
    Character::viewCharStats();
    cout << "================[ UNIQUE STATS ]=================" << endl;
    cout << "Rage Multiplier        : " << this->rageMultiplier << endl;
}

Berserker* Berserker::clone() const {
    return new Berserker(*this);
}