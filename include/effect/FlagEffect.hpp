#ifndef __FLAGEFFECT__HPP__
#define __FLAGEFFECT__HPP__

#include "Effect.hpp"
#include "../unit/unit.hpp"

class FlagEffect : public Effect {
protected:
    string flag;    // stun, invisible, silence, disarmed, exhausted, undying

public:
    FlagEffect();
    FlagEffect(string id, string name, int level, string description, Unit* source, int duration, string flag);
    FlagEffect(const FlagEffect& other);
    ~FlagEffect();
    FlagEffect& operator=(const FlagEffect& other);

    string getFlag();

    virtual void display() const;

    virtual void apply(Unit& target);
    virtual void onTick(Unit& target);
    virtual void remove(Unit& target);

    virtual unique_ptr<Effect> clone() const;
};

#endif