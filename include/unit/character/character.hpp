#include "../unit.hpp"
#include "../../inventory/Inventory.hpp"
#include "../../skill/SkillTree.hpp"
#include <iostream>

using namespace std;

#ifndef CHARACTER_H
#define CHARACTER_H

class Inventory;

class Character : public Unit
{
protected:
   int exp;
   int mastery;
   int gold;
   Inventory *inventory;
   int expToLevelUp;
   
public:
    Character();
    Character(string name, int level, int maxHealth, int maxMana, int healthRegen,
             int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills,
             int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp);
    virtual ~Character();
    Character(const Character& other);
    string getUnitType() override;
    virtual string getCharacterType() = 0;
    int getExp();
    int getMastery();
    int getGold();
    Inventory& getInventory();
    int getExpToLevelUp();
    virtual SkillTree getSkillTree() = 0;
    virtual void setSkillTree(SkillTree skillTree) = 0;
    void addExp(int expObtained);
    void addMastery(int masteryObtained);
    void addGold(int goldObtained);
    void removeGold(int goldRemoved);
    void usePotion(Potion *usedPotion);
    virtual void levelUp() = 0;
    void display();
    virtual void viewCharStats();
    virtual Character* clone() const override = 0;
    int getExpToLevelUp() const { return expToLevelUp; }
    void removeExp(int expRemoved);
};

#endif