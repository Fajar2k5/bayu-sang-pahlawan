#include "../../../include/unit/character/fighter.hpp"
#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

SkillTree Fighter::skillTree;

Fighter::Fighter() : Character()
{
    this->blockChance = 10;
}

Fighter::Fighter(string name, int level, int maxHealth, int maxMana, int healthRegen,
                 int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
                 int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, float blockChance) : Character(name, level, maxHealth,
                                                                                                      maxMana, healthRegen, manaRegen, 0, defense,
                                                                                                      str, dex, intel, skills,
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

string Fighter::getCharacterType() {
    return "Fighter";
}

SkillTree Fighter::getSkillTree() {
    return Fighter::skillTree;
}

void Fighter::setSkillTree(SkillTree skillTree) {
    Fighter::skillTree = skillTree;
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
        BattleLogs::addLog(this->getName() + " blocked the attack!");
        return;
    }
    this->currentHealth -= calculateDamage(enemyDamage, this->defense.calculateValue());
    BattleLogs::addLog(this->getName() + " took\n" + to_string(enemyDamage) + " damage\n");
    if (this->currentHealth <= 0)
    {
        this->currentHealth = 0;
        BattleLogs::addLog(this->getName() + " has died\n");
    }
    else
    {
        BattleLogs::addLog(this->getName() + " has " + to_string(this->currentHealth) + " health left\n");
    }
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
    this->expToLevelUp = this->expToLevelUp * 1.1;
    this->mastery = ((int) level / 3) + 1;
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
}

void Fighter::display()
{
    cout << "         Fighter" << endl;
    Character::display();
}

void Fighter::viewCharStats() {
    Character::viewCharStats();
    cout << "================[ UNIQUE STATS ]=================" << endl;
    cout << "Block Chance       : " << this->blockChance << " %" << endl;
}

Fighter* Fighter::clone() const
{
    return new Fighter(*this);
}