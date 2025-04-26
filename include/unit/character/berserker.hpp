#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef BERSERKER_H
#define BERSERKER_H

class Berserker : public Character {
private :
    double rageMultiplier;
public :
    Berserker();
    ~Berserker();
    Berserker(const Berserker& other);
    double getRageMultiplier();
    void attack(Unit &enemy);
    void useSkill(Skill skill);
    void levelUp() override;
    void reset();
    void display();
};

#endif