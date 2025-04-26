#include <iostream>
#include "attribute.hpp"
using namespace std;

#ifndef STATS_H
#define STATS_H

class Stats
{
private:
    Attribute<int> strength;
    Attribute<int> dexterity;
    Attribute<int> intelligence;
public:
    Stats(/* args */);
    Stats(int str, int dex, int intel);
    ~Stats();
    Stats(const Stats& other);
    Stats& operator=(const Stats& other);
    Attribute<int>& getStrength();
    Attribute<int>& getDexterity();
    Attribute<int>& getIntelligence();
};

#endif