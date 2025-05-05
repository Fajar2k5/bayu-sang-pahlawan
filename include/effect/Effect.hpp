#ifndef __EFFECT__HPP__
#define __EFFECT__HPP__

#include <string>
#include <memory>
#include <iostream>
// #include "../unit/unit.hpp"

class Unit;

using namespace std;

class Effect {
protected:
    string id;
    string name;
    int level;
    string effectType;      // instant, dot
    string description;
    Unit* source;
    int duration;
    int remainingDuration;
    
public:
    Effect();
    Effect(string id, string name, int level, string effectType, string description, Unit* source, int duration);
    Effect(const Effect& other);
    ~Effect();
    Effect& operator=(const Effect& other);

    string getId() const;
    string getName() const;
    int getLevel() const;
    void setLevel(int level);
    string getEffectType() const;
    string getDescription() const;
    Unit* getSource() const;
    void setSource(Unit* source);
    int getDuration() const;
    int getRemainingDuration() const;
    virtual void display() const = 0;

    virtual void apply(Unit& target) = 0;
    virtual void onTick(Unit& target) = 0;
    virtual void remove(Unit& target) = 0;

    virtual unique_ptr<Effect> clone() const = 0;
};

#endif