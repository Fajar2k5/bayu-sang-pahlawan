#include "../../include/unit/stats.hpp"

Stats::Stats(/* args */)
{
    this->strength = Attribute<int>(0);
    this->agility = Attribute<int>(0);
    this->intelligence = Attribute<int>(0);
}

Stats::Stats(int str, int dex, int intel)
{
    this->strength = Attribute<int>(str);
    this->agility = Attribute<int>(dex);
    this->intelligence = Attribute<int>(intel);
}

Stats::~Stats()
{
}

Stats::Stats(const Stats &other)
{
    this->strength = other.strength;
    this->agility = other.agility;
    this->intelligence = other.intelligence;
}

Stats &Stats::operator=(const Stats &other)
{
    this->strength = other.strength;
    this->agility = other.agility;
    this->intelligence = other.intelligence;
    return *this;
}

Attribute<int> &Stats::getStrength()
{
    return this->strength;
}

Attribute<int> &Stats::getAgility()
{
    return this->agility;
}

Attribute<int> &Stats::getIntelligence()
{
    return this->intelligence;
}