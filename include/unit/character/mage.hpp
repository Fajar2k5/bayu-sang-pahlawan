#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef MAGE_H
#define MAGE_H

class Mage : public Character {
private :
    int extraMana;
public:
    static SkillTree skillTree;
public :
    Mage();
    Mage(string name, int level, int maxHealth, int maxMana, int healthRegen,
         int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
         int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, int extraMana);
    ~Mage();
    Mage(const Mage& other);
    string getCharacterType();
    SkillTree getSkillTree();
    void setSkillTree(SkillTree skillTree);
    int getExtraMana();
    void addExtraMana();
    void attack();
    void useSkill(Skill skill, Unit &target);
    void levelUp() override;
    void display() override;
    void viewCharStats();
    Mage* clone() const override;
};

#endif