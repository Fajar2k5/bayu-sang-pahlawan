
#ifndef UNIT_H
#define UNIT_H

#include <iostream>
#include <string>
#include <cmath>
#include "attribute.hpp"
#include "stats.hpp"
#include "../skill/Skill.hpp"
#include "../effect/Effect.hpp"
#include "../cheat/cheat.hpp"
#include "../effect/FlagEffect.hpp"
// #include "../dungeon/dungeon.hpp"
#include "../ui/BattleLogs.hpp"
using namespace std;

class Character;
class Dungeon;
// class FlagEffect;
class Skill;
// class Effect;
class Unit
{
protected:
    string name;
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
    vector<Skill*> skills;
    vector<Effect*> activeEffects;
    bool godMode = false;
public:
    Unit();
    Unit(string name, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, int attackDamage, float defense, int str, int agi, int intel, vector<Skill*> skills);
    ~Unit();
    Unit(const Unit& other);
    Unit& operator=(const Unit& other);
    string getName();
    void setName(string newName);
    virtual string getUnitType() = 0;
    int getLevel();
    int getCurrentHealth();
    int getCurrentMana();
    Attribute<int>& getMaxHealth();
    Attribute<int>& getHealthRegen();
    Attribute<int>& getMaxMana();
    Attribute<int>& getManaRegen();
    Attribute<float>& getDefense();
    Attribute<int>& getattackDamage();
    vector<Skill*> getSkills();
    Stats getStats();
    virtual void attack(Unit& enemy);
    virtual void takeDamage(int enemyDamage);
    int calculateDamage(int attackDamage, float defense);
    void heal(int healValue);
    void restoreMana(int manaValue);
    void addExtraMana();
    bool canUseSkill(Skill skill);
    virtual void useSkill(Skill* usedSkill, Unit& target);
    void addSkill(Skill* newSkill);
    void removeSkill(Skill* deleteSkill);
    void addEffect(Effect* newEffect);
    void removeEffect(Effect* deleteEffect);
    bool effectsHasFlag(string flag);
    virtual void nextTurn();
    virtual void reset();
    virtual void display();
    string generateHealthBar();
    string generateManaBar();
    virtual void viewCharStats();
    friend void cheatOutCombat(Character& c, std::string input);
    friend void cheatInCombat(Dungeon& d, Character& c, std::string input);
    virtual Unit* clone() const = 0;
    void setGodMode(bool godMode) { this->godMode = godMode; }
};

#endif