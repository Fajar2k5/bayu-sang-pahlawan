#include "../../include/effect/Effect.hpp"
#include "../../include/ui/BattleLogs.hpp"

Effect::Effect() {
    this->id = "None";
    this->name = "No Name";
    this->level = 1;
    this->effectType = "None";
    this->description = "No Description";
    this->source = nullptr;
    this->duration = 0;
    this->remainingDuration = 0;
}

Effect::Effect(string id, string name, int level, string effectType, string description, Unit* source, int duration) {
    this->id = id;
    this->name = name;
    this->level = level;
    this->effectType = effectType;
    this->description = description;
    this->source = source;
    this->duration = duration;
    this->remainingDuration = duration;
}

Effect::Effect(const Effect& other) {
    this->id = other.id;
    this->name = other.name;
    this->level = other.level;
    this->effectType = other.effectType;
    this->description = other.description;
    this->source = other.source;
    this->duration = other.duration;
    this->remainingDuration = other.remainingDuration;
}

Effect::~Effect() {}

Effect& Effect::operator=(const Effect& other) {
    this->id = other.id;
    this->name = other.name;
    this->level = other.level;
    this->effectType = other.effectType;
    this->description = other.description;
    this->source = other.source;
    this->duration = other.duration;
    this->remainingDuration = other.remainingDuration;
    return *this;
}

string Effect::getId() const {
    return this->id;
}

string Effect::getName() const {
    return this->name;
}

int Effect::getLevel() const {
    return this->level;
}

void Effect::setLevel(int level) {
    this->level = level;
}

string Effect::getEffectType() const {
    return this->effectType;
}

string Effect::getDescription() const {
    return this->description;
}

Unit* Effect::getSource() const {
    return this->source;
}

void Effect::setSource(Unit* source) {
    this->source = source;
}

int Effect::getDuration() const {
    return this->duration;
}

int Effect::getRemainingDuration() const {
    return this->remainingDuration;
}

// void Effect::display() const {
//     cout << "Id: " << this->id << endl;
//     cout << "Name: " << this->name << endl;
//     cout << "Level: " << this->level << endl;
//     cout << "Effect Type: " << this->effectType << endl;
//     cout << "Description: " << this->description << endl;
//     cout << "Source: " << ((this->source != nullptr)? this->source->getName() : "No Source") << endl;
//     cout << "Duration: " << this->duration << endl;
//     cout << "Remaining Duration: " << this->remainingDuration << endl;
// }