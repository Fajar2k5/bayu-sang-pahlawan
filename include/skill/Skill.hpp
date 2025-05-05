#ifndef __SKILL__HPP__
#define __SKILL__HPP__

#include "../modifier/ISource.hpp"
#include "../modifier/IAmplifier.hpp"
#include <string>
#include <vector>
#include <utility>
#include <memory>
#include "../effect/Effect.hpp"
using namespace std;

class Effect;
class IAmplifier;

class Skill {
protected:
    string id;
    string name;
    string targetType;  // self, allies, enemies, all
    string description;
    int manaCost;
    int masteryCost;
    unique_ptr<ISource> damageSource;
    unique_ptr<IAmplifier> damageAmplifier;
    vector<pair<unique_ptr<Effect>, double>> effectChances;
    
public:
    Skill();
    Skill(string id, string name, string targetType, string description, int manaCost, int masteryCost, 
        unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier, 
        vector<pair<unique_ptr<Effect>, double>> effectChances);
    Skill(const Skill& other);
    ~Skill();
    Skill& operator=(const Skill& other);
    // bool operator==(const Skill& other);
    string getId() const;
    string getName() const;
    string getTargetType() const;
    string getDescription() const;
    int getManaCost() const;
    int getMasteryCost() const;
    int getDamage(Unit& caster) const;
    vector<pair<unique_ptr<Effect>, double>>& getEffectChances();
    void use(Unit& caster, Unit& target);
    void display() const;
};

#endif