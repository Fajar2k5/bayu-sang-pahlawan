#include "../unit.hpp"
#include "character.hpp"
#include "../mob/mob.hpp"
#include <iostream>
#include <vector>

#ifndef MAGE_H
#define MAGE_H

class Necromancer : public Character {
private :
    vector<Mob> summons;
    double summonChance;
public:
    Necromancer();
    ~Necromancer();
    Necromancer(const Necromancer& other);
    vector<Mob> getSummons();
    double getSummonChance();
    void attack(Unit enemy) override;
    void takeDamage(int damage);
    void levelUp() override;
    void reset();
    void display() override;
};

#endif