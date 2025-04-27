#ifndef __SKILL__HPP__
#define __SKILL__HPP__

#include "../modifier/ISource.hpp"
#include "../modifier/IAmplifier.hpp"
#include "../effect/Effect.hpp"
#include <string>
#include <vector>
#include <utility>
#include <memory>
using namespace std;

class Skill {
protected:
    string name;
    string targetType;  // self, allies, enemies, all
    string description;
    int manaCost;
    int masteryCost;
    unique_ptr<ISource> damageSource;
    unique_ptr<IAmplifier> damageAmplifier;
    vector<pair<Effect, double>> effectChances;
    
public:
    Skill();
    Skill(string name, string targetType,string description, int manaCost, int masteryCost, unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier);
    Skill(const Skill& other);
    ~Skill();
    Skill& operator=(const Skill& other);

    string getName() const;
    string getTargetType() const;
    string getDescription() const;
    int getManaCost() const;
    int getMasteryCost() const;
    int getDamage(const Unit& caster) const;
    vector<pair<Effect, double>> getEffectChances() const;
    void use(const Unit& caster, const Unit& target);
    void display() const;
};

#endif