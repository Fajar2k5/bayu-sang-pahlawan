#include "../unit.hpp"
#include "character.hpp"
#include <iostream>
#include <cstdlib>
using namespace std;

#ifndef FIGHTER_H
#define FIGHTER_H

class Fighter : public Character 
{
private :
    // Persentase chance to block an attack (0.0 - 100.0) 
    float blockChance;
public:
    static SkillTree skillTree;

public :
    Fighter();
    Fighter(string name, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
        int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, float blockChance);
    Fighter(const Fighter& other);
    ~Fighter();
    string getCharacterType() override;
    SkillTree getSkillTree();
    void setSkillTree(SkillTree skillTree);
    float getBlockChance();
    bool blockAttack();
    void takeDamage(int enemyDamage);
    bool canUseSkill(Skill skill);
    void useSkill(Skill skill, Unit &target);
    void levelUp() override;
    void display() override;
    void viewCharStats();
    Fighter* clone() const override;
};

#endif