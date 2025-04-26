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
    Berserker(string name, string type, int level, int currentHealth, int currentMana, int maxHealth, int maxMana, int healthRegen,
              int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill> skills, vector<Effect> activeEffects,
              int exp, int mastery, int gold, Inventory *inventory);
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