#include <iostream>
#include "../unit.hpp"
#include "mob.hpp"

#ifndef BASICMOB_H
#define BASICMOB_H

class BasicMob : public Mob
{
public:
    BasicMob(/* args */);
    BasicMob(std::string name, std::string type, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
        std::string mobType, char rank, int healValue, int expDrop);
    ~BasicMob();
    BasicMob(const BasicMob& other);
    void decideMove(Unit& enemy);
    void display();

    BasicMob* clone() const override;
};

#endif
