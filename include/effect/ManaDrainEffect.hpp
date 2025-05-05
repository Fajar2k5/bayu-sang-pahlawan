#ifndef __MANADRAINEFFECT__HPP__
#define __MANADRAINEFFECT__HPP__

#include "Effect.hpp"
#include "../modifier/ISource.hpp"
#include "../modifier/IAmplifier.hpp"
#include <memory>


class ManaDrainEffect : public Effect {
protected:
    unique_ptr<ISource> manaSource;
    unique_ptr<IAmplifier> manaAmplifier;
    float manaStealPercentage;
    
public:
    ManaDrainEffect();
    ManaDrainEffect(string id, string name, int level, string effectType, string description, Unit* source, int duration, unique_ptr<ISource> manaSource, unique_ptr<IAmplifier> manaAmplifier, float manaStealPercentage);
    ManaDrainEffect(const ManaDrainEffect& other);
    ~ManaDrainEffect();
    ManaDrainEffect& operator=(const ManaDrainEffect& other);

    virtual void display() const;

    virtual void apply(Unit& target);
    virtual void onTick(Unit& target);
    virtual void remove(Unit& target);

    virtual unique_ptr<Effect> clone() const;
};

#endif