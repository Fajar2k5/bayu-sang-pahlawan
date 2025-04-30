#include "../../../include/unit/mob/basicmob.hpp"
#include "../../../include/unit/mob/mob.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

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
BasicMob* BasicMob::clone() const {
    return new BasicMob(*this);
}