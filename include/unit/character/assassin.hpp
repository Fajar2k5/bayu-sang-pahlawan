#include "../unit.hpp"
#include "character.hpp"
#include <iostream>
#include <cstdlib>

#ifndef ASSASSIN_H
#define ASSASSIN_H

class Assassin : public Character 
{
private :
    // Persentase chance to deal critical damage (0.0 - 100.0)
    float criticalChance;
    // Critical damage multiplier (1.0 - 2.0)
    float criticalMultiplier;
public:
    static SkillTree skillTree;

public :
    Assassin();
    Assassin(string name, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
        int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, float criticalChance, float criticalMultiplier);
    ~Assassin();
    Assassin(const Assassin& other);
    string getCharacterType() override;
    SkillTree getSkillTree();
    void setSkillTree(SkillTree skillTree);
    float getCriticalChance();
    float getCriticalMultiplier();
    void attack(Unit& enemy);
    void takeDamage(int damage);
    void levelUp() override;
    void display() override;
    void viewCharStats();
    Assassin* clone() const override;
};

#endif