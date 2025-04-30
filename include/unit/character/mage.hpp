#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef MAGE_H
#define MAGE_H

class Mage : public Character {
private :
    int extraMana;
public :
    Mage();
    Mage(string name, string type, int level, int maxHealth, int maxMana, int healthRegen,
         int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
         int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, int extraMana);
    ~Mage();
    Mage(const Mage& other);
    int getExtraMana();
    void addExtraMana();
    void attack();
    void useSkill(Skill skill, Unit &target);
    void levelUp() override;
    void display() override;
    Mage* clone() const override;
};

#endif