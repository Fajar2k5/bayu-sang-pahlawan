#include <iostream>
#include <string>
#include "attribute.hpp"
#include "stats.hpp"
#include "../skill/Skill.hpp"
#include "../effect/Effect.hpp"
using namespace std;

#ifndef UNIT_H
#define UNIT_H

class Unit
{
protected:
    string name;
    string type;
    int level;
    int currentHealth;
    int currentMana;
    Attribute<int> maxHealth;
    Attribute<int> maxMana;
    Attribute<int> healthRegen;
    Attribute<int> manaRegen;
    Attribute<int> attackDamage;
    Attribute<float> defense;
    Stats stats;
    vector<Skill> skills;
    vector<Effect> activeEffects;
public:
    Unit();
    Unit(string name, string type, int level, int currentHealth, int currentMana, int maxHealth, int maxMana, int healthRegen,
         int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill> skills, vector<Effect> activeEffects);
    ~Unit();
    Unit(const Unit& other);
    Unit& operator=(const Unit& other);
    string getName();
    void setName(string newName);
    string getUnitType();
    int getLevel();
    int getCurrentHealth();
    int getCurrentMana();
    Attribute<int> getMaxHealth();
    Attribute<int> getHealthRegen();
    Attribute<int> getMaxMana();
    Attribute<int> getManaRegen();
    Attribute<int> getDefense();
    Attribute<int> getattackDamage();
    vector<Skill> getSkill();
    Stats getStats();
    virtual void attack(Unit& enemy);
    virtual void takeDamage(int enemyDamage);
    friend int calculateDamage(double attackDamage, double defense);
    void heal(int healValue);
    void restoreMana(int manaValue);
    void addExtraMana();
    virtual void useSkill(Skill usedSkill, Unit& target);
    void addSkill(Skill newSkill);
    void removeSkill(Skill deleteSkill);
    void addEffect(Effect newEffect);
    void removeEffect(Effect deleteEffect);
    void nextTurn();
    virtual void reset();
    virtual void display();
};

#endif