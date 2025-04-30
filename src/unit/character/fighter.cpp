#include "../../../include/unit/character/fighter.hpp"
#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

Fighter::Fighter() : Character()
{
    this->blockChance = 10;
}

Fighter::Fighter(string name, string type, int level, int maxHealth, int maxMana, int healthRegen,
                 int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
                 int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, float blockChance) : Character(name, type, level, maxHealth,
                                                                                                      maxMana, healthRegen, manaRegen, attackDamage, defense,
                                                                                                      str, dex, intel, skills, activeEffects,
                                                                                                      exp, mastery, gold, inventory, expToLevelUp)
{
    this->blockChance = blockChance;
    this->attackDamage = Attribute<int>(1.2 * this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + this->stats.getIntelligence().calculateValue());
}

Fighter::Fighter(const Fighter& other) : Character(other)
{
    this->blockChance = other.blockChance;
}

Fighter::~Fighter() {
    
}

float Fighter::getBlockChance()
{
    return this->blockChance;
}

bool Fighter::blockAttack()
{
    srand(time(0));
    float randomChance = static_cast<float>(rand()) / RAND_MAX * 100.0f;
    return randomChance <= this->blockChance;
}

void Fighter::takeDamage(int enemyDamage)
{
    if (this->blockAttack())
    {
        return;
    }
    this->currentHealth -= calculateDamage(enemyDamage, this->defense.calculateValue());
}

bool Fighter::canUseSkill(Skill skill)
{
    return this->currentMana >= skill.getManaCost();
}

void Fighter::useSkill(Skill skill, Unit &target)
{
    this->currentMana -= skill.getManaCost();
    skill.use(*this, target);
    this->heal(this->stats.getStrength().calculateValue());
}

void Fighter::levelUp()
{
    this->level++;
    this->maxHealth.addBase(10);
    this->maxMana.addBase(5);
    this->defense.addBase(5);
    this->stats.getStrength().addBase(4);
    this->stats.getAgility().addBase(2);
    this->stats.getIntelligence().addBase(2);
    this->blockChance += 1;
    this->attackDamage = Attribute<int>(1.2 * this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + this->stats.getIntelligence().calculateValue());
    this->exp -= this->expToLevelUp;
    this->expToLevelUp = this->expToLevelUp * 1.2;

}

void Fighter::display()
{
    cout << "Fighter NIH BOSS" << endl;
    cout << "Nama : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Block Chance : " << this->blockChance << "%" << endl;
    Character::display();
}

Fighter* Fighter::clone() const
{
    return new Fighter(*this);
}