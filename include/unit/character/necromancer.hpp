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
    Necromancer();
    Necromancer(string name, string type, int level, int maxHealth, int maxMana, int healthRegen,
                int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
                int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, vector<Mob*> summons, double summonChance);
    ~Necromancer();
    Necromancer(const Necromancer& other);
    vector<Mob*> getSummons();
    double getSummonChance();
    void summonHelper(BasicMob& enemy);
    void summon();
    void attack(Unit& enemy) override;
    void takeDamage(int damage);
    friend int calculateDamage(int attackDamage, float defense);
    void levelUp() override;
    void reset();
    void display() override;
};

#endif