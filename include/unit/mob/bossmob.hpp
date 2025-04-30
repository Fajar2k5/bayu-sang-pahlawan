#include <iostream>
#include "../unit.hpp"
#include "mob.hpp"

#ifndef BOSSMOB_H
#define BOSSMOB_H

class BossMob : public Mob
{
private:
    bool raged;
public:
    BossMob(/* args */);
    ~BossMob();
    BossMob(const BossMob& other);
    bool isRaged();
    // void takeDamage(int damage);
    void rage();
    void decideMove(Unit& enemy);
    void display();

    BossMob* clone() const override;
};

#endif