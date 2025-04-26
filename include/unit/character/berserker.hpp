#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef BERSERKER_H
#define BERSERKER_H

class Berserker : public Character {
private :
    float baseRageMultiplier;
    float rageMultiplier;
public :
    Berserker();
    ~Berserker();
    Berserker(const Berserker& other);
    float getRageMultiplier();
    int calculateDamage(int attackDamage, float defense);
    void attack(Unit& enemy) override;
    void useSkill(Skill skill, Unit &target) override;
    void levelUp() override;
    void rage();
    void reset();
    void display();
};

#endif