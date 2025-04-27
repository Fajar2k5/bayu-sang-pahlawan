#include "basicmob.hpp"
#include "mob.hpp"
#include "unit.hpp"
#include "attribute.hpp"
#include "stats.hpp"

BasicMob::BasicMob() : Mob() {
    this->mobType = "Basic";
}

BasicMob::~BasicMob() {
}

BasicMob::BasicMob(const BasicMob& other) : Mob(other) {
    this->mobType = other.mobType;
}

void BasicMob::decideMove() {
}

void BasicMob::display() {
    cout << "Basic Mob" << endl;
    cout << "Name : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Mob Type : " << this->mobType << endl;
}