#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef ASSASSIN_H
#define ASSASSIN_H

class Assassin : public Character 
{
private :
    double criticalChance;
    double criticalMultiplier;

public :
    Assassin();
    ~Assassin();
    Assassin(const Assassin& other);
    double getCriticalChance();
    double getCriticalMultiplier();
    void attack(Unit enemy);
    void takeDamage(int damage);
    void levelUp() override;
    void display() override;
};

#endif