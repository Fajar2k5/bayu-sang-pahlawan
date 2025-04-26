#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef BERSERKER_H
#define BERSERKER_H

class Berserker : public Character {
private :
    float rageMultiplier;
public :
    Berserker();
    ~Berserker();
    Berserker(const Berserker& other);
    float getRageMultiplier();
    void useSkill(Skill skill);
    void levelUp() override;
    void rage();
    void reset();
    void display();
};

#endif