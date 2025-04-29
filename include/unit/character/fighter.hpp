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

public :
    Fighter();
    Fighter::Fighter(string name, string type, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
        int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, float blockChance);
    ~Fighter();
    Fighter(const Fighter& other);
    float getBlockChance();
    bool blockAttack();
    friend int calculateDamage(double attackDamage, double defense);
    void takeDamage(int enemyDamage);
    bool Fighter::canUseSkill(Skill skill);
    void useSkill(Skill skill, Unit &target);
    void levelUp() override;
    void display() override;
};

#endif