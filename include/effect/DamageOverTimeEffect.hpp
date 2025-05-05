#ifndef __DAMAGEOVERTIMEEFFECT__HPP__
#define __DAMAGEOVERTIMEEFFECT__HPP__

#include "Effect.hpp"
#include "../modifier/ISource.hpp"
#include "../modifier/IAmplifier.hpp"
#include <memory>
#include "../unit/unit.hpp"


class DamageOverTimeEffect : public Effect {
protected:
    unique_ptr<ISource> damageSource;
    unique_ptr<IAmplifier> damageAmplifier;
    
public:
    DamageOverTimeEffect();
    DamageOverTimeEffect(string id, string name, int level, string effectType, string description, Unit* source, int duration, unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier);
    DamageOverTimeEffect(const DamageOverTimeEffect& other);
    ~DamageOverTimeEffect();
    DamageOverTimeEffect& operator=(const DamageOverTimeEffect& other);

    virtual void display() const;

    virtual void apply(Unit& target);
    virtual void onTick(Unit& target);
    virtual void remove(Unit& target);

    virtual unique_ptr<Effect> clone() const;
};

#endif