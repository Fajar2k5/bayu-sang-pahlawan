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

int calculateDamage(int attackDamage, float defense) {
    float k = 10;
    return (int) attackDamage * (1.0 / (1.0 + (defense / k)));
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
    this->defense.addBase(1);
    this->stats.getStrength().addBase(3);
    this->stats.getAgility().addBase(1);
    this->stats.getIntelligence().addBase(1);
    this->blockChance += 1;
    this->attackDamage = Attribute<int>(5 * this->stats.getStrength().calculateValue());
}

void Fighter::display()
{
    cout << "Fighter NIH BOSS" << endl;
    cout << "Nama : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Block Chance : " << this->blockChance << "%" << endl;
}
