
#ifndef MOB_H
#define MOB_H

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "../unit.hpp"
#include "../../inventory/Inventory.hpp"
using namespace std;

class Unit;

class Mob : public Unit
{
protected:
    string mobType;
    char rank;
    int healValue;
    int expDrop;
    vector<pair<string, double>> lootChance;
    vector<double> skillChance;
public:
    Mob(/* args */);
    Mob(string name, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills,
        char rank, int healValue, int expDrop);
    ~Mob();
    Mob(const Mob& other);
    string getUnitType() override;
    virtual string getMobType() = 0;
    char getRank();
    void setRank(char newRank);
    int getHealValue();
    void setHealValue(int newHealValue);
    int getExpDrop();
    void setExpDrop(int newExpDrop);
    void addSkill(Skill* newSkill, double chance);
    vector<pair<string, double> > getLootChance();
    void addLoot(string item, double chance);
    void dropLoot(Inventory& inventory);
    virtual void decideMove(Unit& enemy) = 0;
    void levelUp(int level);
    double getRandomDouble();
    Mob* clone() const override = 0;
};

#endif