#include "../../../include/unit/character/mage.hpp"
#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

Mage::Mage() : Character()
{
    this->extraMana = 5;
}

Mage::Mage(string name, string type, int level, int maxHealth, int maxMana, int healthRegen,
           int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
           int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, int extraMana) : Character(name, type, level, maxHealth,
                                                                                            maxMana, healthRegen, manaRegen, attackDamage, defense,
                                                                                            str, dex, intel, skills, activeEffects,
                                                                                            exp, mastery, gold, inventory, expToLevelUp)
{
    this->extraMana = extraMana;
}

Mage::~Mage()
{
}

Mage::Mage(const Mage &other) : Character(other)
{
    this->extraMana = other.extraMana;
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
    this->defense.addBase(1);
    this->stats.getIntelligence().addBase(3);
    this->stats.getStrength().addBase(1);
    this->stats.getAgility().addBase(1);
    this->attackDamage = Attribute<int>(5 * this->stats.getIntelligence().calculateValue());
    this->extraMana += 5;
}

void Mage::display()
{
    cout << "Mage NIH BOSS" << endl;
    cout << "Nama : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Extra Mana : " << this->extraMana << endl;
    Character::display();
}

Mage* Mage::clone() const
{
    return new Mage(*this);
}