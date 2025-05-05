#ifndef __ATTRIBUTEEFFECT__HPP__
#define __ATTRIBUTEEFFECT__HPP__

#include "Effect.hpp"
#include "../unit/attribute.hpp"
#include "../unit/unit.hpp"
#include <unordered_map>
#include <functional>
using ModifierFuncInt = std::function<Attribute<int>&(Unit*)>;
using ModifierFuncFloat = std::function<Attribute<float>&(Unit*)>;

class AttributeEffect : public Effect {
protected:
    string attributeName;   // maxhealth, healthregen, maxmana, manaregen, attackdamage, defense, strength, agility, intelligence
    int bonus;
    float multiplier;

    static unordered_map<string, ModifierFuncInt> intAttrFuncs;
    static unordered_map<string, ModifierFuncFloat> floatAttrFuncs;
public:
    AttributeEffect();
    AttributeEffect(string id, string name, int level, string description, Unit* source, int duration, string attributeName, int bonus, float multiplier);
    AttributeEffect(const AttributeEffect& other);
    ~AttributeEffect();
    AttributeEffect& operator=(const AttributeEffect& other);

    virtual void display() const;

    virtual void apply(Unit& target);
    virtual void onTick(Unit& target);
    virtual void remove(Unit& target);

    virtual unique_ptr<Effect> clone() const;
};

#endif