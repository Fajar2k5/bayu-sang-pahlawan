#include "../../include/unit/stats.hpp"

Stats::Stats(/* args */) {
    this->strength = Attribute<int>(0);
    this->dexterity = Attribute<int>(0);
    this->intelligence = Attribute<int>(0);
}

Stats::Stats(int str, int dex, int intel) {
    this->strength = Attribute<int>(str);
    this->dexterity = Attribute<int>(dex);
    this->intelligence = Attribute<int>(intel);
}

Stats::~Stats() {

}

Stats::Stats(const Stats& other) {
    this->strength = other.strength;
    this->dexterity = other.dexterity;
    this->intelligence = other.intelligence;
}

Stats& Stats::operator=(const Stats& other) {
    this->strength = other.strength;
    this->dexterity = other.dexterity;
    this->intelligence = other.intelligence;
    return *this;
}

Attribute<int>& Stats::getStrength() {
    return this->strength;
}

Attribute<int>& Stats::getDexterity() {
    return this->dexterity;
}

Attribute<int>& Stats::getIntelligence() {
    return this->intelligence;
}