#include "../../../include/unit/character/assassin.hpp"
#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

SkillTree Assassin::skillTree;

Assassin::Assassin() : Character() {
    this->criticalChance = 20;
    this->criticalMultiplier = 1.5;
}

Assassin::Assassin(string name, int level, int maxHealth, int maxMana, int healthRegen,
                   int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
                   int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, float criticalChance, float criticalMultiplier) : 
                   Character(name, level, maxHealth,
                             maxMana, healthRegen, manaRegen, 0, defense,
                             str, dex, intel, skills,
                             exp, mastery, gold, inventory, expToLevelUp) {
    this->criticalChance = criticalChance;
    this->criticalMultiplier = criticalMultiplier;
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + 1.2 * this->stats.getAgility().calculateValue() + this->stats.getIntelligence().calculateValue());
}

Assassin::~Assassin() {
}

Assassin::Assassin(const Assassin& other) : Character(other) {
    this->criticalChance = other.criticalChance;
    this->criticalMultiplier = other.criticalMultiplier;
}

string Assassin::getCharacterType() {
    return "Assassin";
}

SkillTree Assassin::getSkillTree() {
    return Assassin::skillTree;
}

void Assassin::setSkillTree(SkillTree skillTree) {
    Assassin::skillTree = skillTree;
}

float Assassin::getCriticalChance() {
    return this->criticalChance;
}

float Assassin::getCriticalMultiplier() {
    return this->criticalMultiplier;
}

int calculateDamage(int attackDamage, float defense) {
    float k = 10;
    return (int) attackDamage * (1.0 / (1.0 + (defense / k)));
}

void Assassin::attack(Unit& enemy) {
    srand(time(0));
    float randomChance = static_cast<float>(rand()) / RAND_MAX * 100.0f;
    // int damage = calculateDamage(this->getattackDamage().calculateValue(), enemy.getDefense().calculateValue());
    int damage = this->getattackDamage().calculateValue();
    if (randomChance <= this->criticalChance) {
        damage *= this->criticalMultiplier;
    }
    BattleLogs::addLog(this->getName() + " dealt\n" + to_string(damage) + " damage\n" + "to " + enemy.getName());
    enemy.takeDamage(damage);
}

void Assassin::takeDamage(int damage) {
    float missChance = (this->stats.getAgility().calculateValue()) / (100 + this->stats.getAgility().calculateValue());
    srand(time(0));
    float randomChance = static_cast<float>(rand()) / RAND_MAX * 100.0f;
    if (randomChance <= missChance)
    {
        BattleLogs::addLog(this->getName() + " dodged the attack\n");
        return;
    }
    Unit::takeDamage(damage);
}

void Assassin::levelUp() {
    this->level++;
    this->maxHealth.addBase(10);
    this->maxMana.addBase(5);
    // this->attackDamage.addBase(5);
    this->defense.addBase(5);
    this->stats.getStrength().addBase(4);
    this->stats.getAgility().addBase(2);
    this->stats.getIntelligence().addBase(2);
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + 1.2 * this->stats.getAgility().calculateValue() + this->stats.getIntelligence().calculateValue());
    this->exp -= this->expToLevelUp;
    this->expToLevelUp = this->expToLevelUp * 1.1;
    this->criticalChance += 1;
    this->criticalMultiplier += 0.05;
    this->mastery = ((int) level / 3) + 1; 
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
}

void Assassin::display() {
    cout << "        Assassin" << endl;
    Character::display();
}

void Assassin::viewCharStats() {
    Character::viewCharStats();
    cout << "================[ UNIQUE STATS ]=================" << endl;
    cout << "Critical Chance        : " << this->criticalChance << " %" << endl;
    cout << "Critical Multiplier    : " << this->criticalMultiplier << endl;
}

Assassin* Assassin::clone() const {
    return new Assassin(*this);
}