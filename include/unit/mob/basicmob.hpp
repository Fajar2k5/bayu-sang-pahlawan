#include <iostream>
#include "../unit.hpp"
#include "mob.hpp"

#ifndef BASICMOB_H
#define BASICMOB_H

class BasicMob : public Mob
{
public:
    BasicMob(/* args */);
    ~BasicMob();
    BasicMob(const BasicMob& other);
    void decideMove(Unit& enemy);
    void display();

    BasicMob* clone() const override;
};

#endif