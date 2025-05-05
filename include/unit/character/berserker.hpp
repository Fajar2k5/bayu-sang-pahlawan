#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef BERSERKER_H
#define BERSERKER_H

class Berserker : public Character {
private :
    float baseRageMultiplier;
    float rageMultiplier;
public:
    static SkillTree skillTree;
public :
    Berserker();
    Berserker(string name, int level, int maxHealth, int maxMana, int healthRegen,
              int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills, 
              int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp);
    ~Berserker();
    Berserker(const Berserker& other);
    string getCharacterType() override;
    SkillTree getSkillTree();
    void setSkillTree(SkillTree skillTree);
    float getRageMultiplier();
    void attack(Unit& enemy) override;
    void useSkill(Skill skill, Unit &target);
    void levelUp() override;
    void rage();
    void reset();
    void display();
    void viewCharStats();
    Berserker* clone() const override;
};

#endif