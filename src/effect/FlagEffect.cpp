#include "../../include/effect/FlagEffect.hpp"

FlagEffect::FlagEffect() : Effect() {
    this->effectType = "flag";
    this->flag = "None";
}

FlagEffect::FlagEffect(string id, string name, int level, string description, Unit* source, int duration, string flag) : 
                Effect(id, name, level, "flag", description, source, duration) {
    this->flag = flag;
}

FlagEffect::FlagEffect(const FlagEffect& other) : Effect(other) {
    this->flag = other.flag;
}

FlagEffect::~FlagEffect() {}

FlagEffect& FlagEffect::operator=(const FlagEffect& other) {
    Effect::operator=(other);
    this->flag = other.flag;
    return *this;
}

string FlagEffect::getFlag() {
    return this->flag;
}

void FlagEffect::display() const {
    cout << "Id: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    cout << "Level: " << this->level << endl;
    cout << "Effect Type: " << this->effectType << endl;
    cout << "Description: " << this->description << endl;
    cout << "Source: " << ((this->source != nullptr)? this->source->getName() : "No Source") << endl;
    cout << "Duration: " << this->duration << endl;
    cout << "Remaining Duration: " << this->remainingDuration << endl;
}

void FlagEffect::apply(Unit& target) {
    BattleLogs::addLog(target.getName() + " got " + this->getName());
}

void FlagEffect::onTick(Unit& target) {
    this->remainingDuration--;
}

void FlagEffect::remove(Unit& target) {
    BattleLogs::addLog(target.getName() + " lost " + this->getName());
}

unique_ptr<Effect> FlagEffect::clone() const {
    return make_unique<FlagEffect>(*this);
}