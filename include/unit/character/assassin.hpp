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

public :
    Assassin();
    Assassin(string name, string type, int level, int currentHealth, int currentMana, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill> skills, vector<Effect> activeEffects,
        int exp, int mastery, int gold, Inventory *inventory, float criticalChance, float criticalMultiplier);
    ~Assassin();
    Assassin(const Assassin& other);
    float getCriticalChance();
    float getCriticalMultiplier();
    friend int calculateDamage(int attackDamage, float defense);
    void attack(Unit enemy);
    // void takeDamage(int damage);
    void levelUp() override;
    void display() override;
};

#endif