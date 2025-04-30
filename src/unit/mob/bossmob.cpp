#include "../../../include/unit/mob/bossmob.hpp"
#include "../../../include/unit/mob/mob.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

BossMob::BossMob() : Mob() {
    this->raged = false;
}

BossMob::~BossMob() {
}

BossMob::BossMob(const BossMob& other) : Mob(other) {
    this->raged = other.raged;
}

bool BossMob::isRaged() {
    return this->raged;
}

void BossMob::rage() {
    this->raged = true;
    this->attackDamage.addMultiplier("Rage", 1.5);
    this->defense.addMultiplier("Rage", 1.5);
    this->currentHealth += this->healValue;
    if (this->currentHealth > this->maxHealth.calculateValue()) {
        this->currentHealth = this->maxHealth.calculateValue();
    }
}

void BossMob::decideMove() {
    
}

void BossMob::display() {
    cout << "Boss Mob" << endl;
    cout << "Name : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Mob Type : " << this->mobType << endl;
    cout << "Raged : " << (this->raged ? "Yes" : "No") << endl;
}
BossMob* BossMob::clone() const {
    return new BossMob(*this);
}