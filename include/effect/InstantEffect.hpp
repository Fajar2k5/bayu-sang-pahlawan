#ifndef __INSTANTEFFECT__HPP__
#define __INSTANTEFFECT__HPP__

#include "Effect.hpp"
#include "../unit/unit.hpp"

class InstantEffect : public Effect {
protected:
    int healthAddition;
    int manaAddition;

public:
    InstantEffect();
    InstantEffect(string id, string name, int level, string description, Unit* source, int duration, int healthAddition, int manaAddition);
    InstantEffect(const InstantEffect& other);
    ~InstantEffect();
    InstantEffect& operator=(const InstantEffect& other);

    virtual void display() const;

    virtual void apply(Unit& target);
    virtual void onTick(Unit& target);
    virtual void remove(Unit& target);

    virtual unique_ptr<Effect> clone() const;
};

#endif