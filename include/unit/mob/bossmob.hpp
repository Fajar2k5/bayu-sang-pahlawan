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
    BossMob(std::string name, std::string type, int level, int maxHealth, int maxMana, int healthRegen,
        int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills, vector<Effect*> activeEffects,
        std::string mobType, char rank, int healValue, int expDrop);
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
