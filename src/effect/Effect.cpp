#include "../../include/effect/Effect.hpp"

Effect::Effect() {
    this->name = "No Name";
    this->effectType = "None";
    this->description = "No Description";
    this->source = nullptr;
    this->duration = 0;
    this->remainingDuration = 0;
}

Effect::Effect(string name, string effectType, string description, Unit* source, int duration) {
    this->name = name;
    this->effectType = effectType;
    this->description = description;
    this->source = source;
    this->duration = duration;
    this->remainingDuration = duration;
}

Effect::Effect(const Effect& other) {
    this->name = other.name;
    this->effectType = other.effectType;
    this->description = other.description;
    this->source = other.source;
    this->duration = other.duration;
    this->remainingDuration = other.remainingDuration;
}

Effect::~Effect() {}

Effect& Effect::operator=(const Effect& other) {
    this->name = other.name;
    this->effectType = other.effectType;
    this->description = other.description;
    this->source = other.source;
    this->duration = other.duration;
    this->remainingDuration = other.remainingDuration;
    return *this;
}

string Effect::getName() const {
    return this->name;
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