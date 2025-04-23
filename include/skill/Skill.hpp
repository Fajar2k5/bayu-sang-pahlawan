#ifndef __SKILL__HPP__
#define __SKILL__HPP__

#include "../damageModifier/IDamageSource.hpp"
#include "../damageModifier/IDamageAmplifier.hpp"
#include "../effect/Effect.hpp"
#include <string>
#include <vector>
#include <utility>
using namespace std;

class Skill {
protected:
    string name;
    string targetType;  // self, allies, enemies, all
    string description;
    int manaCost;
    int masteryCost;
    IDamageSource* damageSource;
    IDamageAmplifier* damageAmplifier;
    vector<pair<Effect, double>> effectChances;
    
public:
    Skill();
    Skill(string name, string description);
    Skill(const Skill& other);
    ~Skill();
    Skill& operator=(const Skill& other);

    string getName() const;
    string getTargetType() const;
    string getDescription() const;
    int getManaCost() const;
    int getMasteryCost() const;
    int getDamage(const Unit& target) const;
    vector<pair<Effect, double>> getEffectChances() const;
    void display() const;
};

#endif