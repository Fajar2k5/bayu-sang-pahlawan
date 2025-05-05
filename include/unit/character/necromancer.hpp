#include "../unit.hpp"
#include "character.hpp"
#include "../mob/mob.hpp"
#include "../mob/basicmob.hpp"
#include "../mob/bossmob.hpp"
#include <iostream>
#include <vector>
#include <cstdlib>

#ifndef NECROMANCER_H
#define NECROMANCER_H

class Necromancer : public Character {
private :
    vector<Mob*> summons;
    double summonChance;
public:
    static SkillTree skillTree;
public:
    Necromancer();
    Necromancer(string name, int level, int maxHealth, int maxMana, int healthRegen,
                int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
                int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, vector<Mob*> summons, double summonChance);
    ~Necromancer();
    Necromancer(const Necromancer& other);
    string getCharacterType() override;
    SkillTree getSkillTree();
    void setSkillTree(SkillTree skillTree);
    vector<Mob*> getSummons();
    double getSummonChance();
    void summonHelper(BasicMob& enemy);
    void summon();
    void attack(Unit& enemy) override;
    void takeDamage(int damage);
    void levelUp() override;
    void reset();
    void display() override;
    void viewCharStats();
    Necromancer* clone() const override;
};

#endif