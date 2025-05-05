#ifndef __LIFESTEALEFFECT__HPP__
#define __LIFESTEALEFFECT__HPP__

#include "Effect.hpp"
#include "../modifier/ISource.hpp"
#include "../modifier/IAmplifier.hpp"
#include <memory>


class LifeStealEffect : public Effect {
protected:
    unique_ptr<ISource> damageSource;
    unique_ptr<IAmplifier> damageAmplifier;
    float lifeStealPercentage;
    
public:
    LifeStealEffect();
    LifeStealEffect(string id, string name, int level, string effectType, string description, Unit* source, int duration, unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier, float lifeStealPercentage);
    LifeStealEffect(const LifeStealEffect& other);
    ~LifeStealEffect();
    LifeStealEffect& operator=(const LifeStealEffect& other);

    virtual void display() const;

    virtual void apply(Unit& target);
    virtual void onTick(Unit& target);
    virtual void remove(Unit& target);

    virtual unique_ptr<Effect> clone() const;
};

#endif