#include "../../../include/unit/character/mage.hpp"
#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

SkillTree Mage::skillTree;

Mage::Mage() : Character()
{
    this->extraMana = 5;
}

Mage::Mage(string name, int level, int maxHealth, int maxMana, int healthRegen,
           int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills, 
           int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, int extraMana) : Character(name, level, maxHealth,
                                                                                            maxMana, healthRegen, manaRegen, 0, defense,
                                                                                            str, dex, intel, skills,
                                                                                            exp, mastery, gold, inventory, expToLevelUp)
{
    this->extraMana = extraMana;
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + 1.2 * this->stats.getIntelligence().calculateValue());
}

Mage::~Mage()
{
}

Mage::Mage(const Mage &other) : Character(other)
{
    this->extraMana = other.extraMana;
}

string Mage::getCharacterType() {
    return "Mage";
}

SkillTree Mage::getSkillTree() {
    return Mage::skillTree;
}

void Mage::setSkillTree(SkillTree skillTree) {
    Mage::skillTree = skillTree;
}

int Mage::getExtraMana()
{
    return this->extraMana;
}

void Mage::addExtraMana()
{
    this->currentMana += extraMana;
}

void Mage::useSkill(Skill skill, Unit &target)
{
    skill.use(*this, target);
    this->restoreMana(this->extraMana);
}

void Mage::levelUp()
{
    this->level++;
    this->maxHealth.addBase(10);
    this->maxMana.addBase(5);
    this->defense.addBase(5);
    this->stats.getIntelligence().addBase(4);
    this->stats.getStrength().addBase(2);
    this->stats.getAgility().addBase(2);
    this->extraMana += 5;
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + 1.2 * this->stats.getIntelligence().calculateValue());
    this->exp -= this->expToLevelUp;
    this->expToLevelUp = this->expToLevelUp * 1.1;
    this->mastery = ((int) level / 3) + 1; 
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
}


void Mage::display()
{
    cout << "           Mage" << endl;
    Character::display();
}

void Mage::viewCharStats() {
    Character::viewCharStats();
    cout << "================[ UNIQUE STATS ]=================" << endl;
    cout << "Extra Mana         : " << this->extraMana << endl;
}

Mage* Mage::clone() const
{
    return new Mage(*this);
}