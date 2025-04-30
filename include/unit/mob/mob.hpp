#include <iostream>
#include <vector>
#include "../unit.hpp"
using namespace std;

#ifndef MOB_H
#define MOB_H

class Mob : public Unit
{
protected:
    string mobType;
    char rank;
    int healValue;
    int expDrop;
    vector<pair<string, double> > lootChance;
public:
    Mob(/* args */);
    Mob(string name, string type, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
        string mobType, char rank, int healValue, int expDrop);
    ~Mob();
    Mob(const Mob& other);
    string getMobType();
    char getRank();
    int getHealValue();
    int getExpDrop();
    vector<pair<string, double> > getLootChance();
    virtual void decideMove() = 0;
    virtual Mob* clone() const override = 0;
};

#endif