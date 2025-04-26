#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef FIGHTER_H
#define FIGHTER_H

class Fighter : public Character 
{
private :
    float blockChance;

public :
    Fighter();
    ~Fighter();
    Fighter(const Fighter& other);
    float getBlockChance();
    void takeDamage();
    void useSkill(Skill skill);
    void levelUp() override;
    void display() override;
};

#endif