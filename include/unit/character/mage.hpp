#include "../unit.hpp"
#include "character.hpp"
#include <iostream>

#ifndef MAGE_H
#define MAGE_H

class Mage : public Character {
private :
    int extraMana;
public :
    Mage();
    ~Mage();
    Mage(const Mage& other);
    int getExtraMana();
    void attack(Unit &enemy);
    void useSkill() override;
    void levelUp() override;
    void display() override;
};

#endif