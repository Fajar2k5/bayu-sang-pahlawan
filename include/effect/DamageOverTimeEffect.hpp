#ifndef __DAMAGEOVERTIMEEFFECT__HPP__
#define __DAMAGEOVERTIMEEFFECT__HPP__

#include "Effect.hpp"
#include "../damageModifier/IDamageSource.hpp"
#include "../damageModifier/IDamageAmplifier.hpp"
#include <memory>


class DamageOverTimeEffect : public Effect {
protected:
    IDamageSource* damageSource;
    IDamageAmplifier* damageAmplifier;
    
public:
    DamageOverTimeEffect();
    DamageOverTimeEffect(string name, string effectType, string description, Unit* source, int duration, 
        IDamageSource* damageSource, IDamageAmplifier* damageAmplifier);
    DamageOverTimeEffect(const DamageOverTimeEffect& other);
    ~DamageOverTimeEffect();
    DamageOverTimeEffect& operator=(const DamageOverTimeEffect& other);

    virtual void apply(Unit& target);
    virtual void onTick(Unit& target);
    virtual void remove(Unit& target);
};

#endif