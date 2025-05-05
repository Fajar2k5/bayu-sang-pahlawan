#include "../../include/effect/InstantEffect.hpp"

InstantEffect::InstantEffect() : Effect() {
    this->effectType = "instant";
    this->healthAddition = 0;
    this->manaAddition = 0;
}

InstantEffect::InstantEffect(string id, string name, int level, string description, Unit* source, int duration, int healthAddition, int manaAddition) : 
                Effect(id, name, level, "instant", description, source, duration) {
    this->healthAddition = healthAddition;
    this->manaAddition = manaAddition;
}

InstantEffect::InstantEffect(const InstantEffect& other) : Effect(other) {
    this->healthAddition = other.healthAddition;
    this->manaAddition = other.manaAddition;
}

InstantEffect::~InstantEffect() {}

InstantEffect& InstantEffect::operator=(const InstantEffect& other) {
    Effect::operator=(other);
    this->healthAddition = other.healthAddition;
    this->manaAddition = other.manaAddition;
    return *this;
}

void InstantEffect::display() const {
    cout << "Id: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    cout << "Level: " << this->level << endl;
    cout << "Effect Type: " << this->effectType << endl;
    cout << "Description: " << this->description << endl;
    cout << "Source: " << ((this->source != nullptr)? this->source->getName() : "No Source") << endl;
    cout << "Duration: " << this->duration << endl;
    cout << "Remaining Duration: " << this->remainingDuration << endl;
}

void InstantEffect::apply(Unit& target) {
    BattleLogs::addLog(target.getName() + " got " + this->getName());
    if (this->healthAddition > 0) {
        target.heal(this->healthAddition * this->level);
    } else if (this->healthAddition < 0) {
        target.takeDamage(-this->healthAddition * this->level);
    }

    if (this->manaAddition > 0) {
        target.restoreMana(this->manaAddition * this->level);
    }
}

void InstantEffect::onTick(Unit& target) {
    this->remainingDuration--;
}

void InstantEffect::remove(Unit& target) {}

unique_ptr<Effect> InstantEffect::clone() const {
    return make_unique<InstantEffect>(*this);
}