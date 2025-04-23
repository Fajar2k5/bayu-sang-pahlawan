#include "../../include/effect/DamageOverTimeEffect.hpp"

DamageOverTimeEffect::DamageOverTimeEffect() : Effect() {
    this->effectType = "dos";
    this->damageSource = nullptr;
    this->damageAmplifier = nullptr;
}

DamageOverTimeEffect::DamageOverTimeEffect(string name, string effectType, string description, Unit* source, int duration, 
        IDamageSource* damageSource, IDamageAmplifier* damageAmplifier) : Effect(name, effectType, description, source, duration) {
    this->effectType = "dos";
    this->damageSource = damageSource;
    this->damageAmplifier = damageAmplifier;
}

DamageOverTimeEffect::DamageOverTimeEffect(const DamageOverTimeEffect& other) : Effect(other) {
    this->effectType = "dos";
    this->damageSource = other.damageSource;
    this->damageAmplifier = other.damageAmplifier;
}

DamageOverTimeEffect::~DamageOverTimeEffect() {}

DamageOverTimeEffect& DamageOverTimeEffect::operator=(const DamageOverTimeEffect& other) {
    this->Effect::operator=(other);
    this->damageSource = other.damageSource;
    this->damageAmplifier = other.damageAmplifier;
    return *this;
}

void DamageOverTimeEffect::apply(Unit& target) {}

void DamageOverTimeEffect::onTick(Unit& target) {
    if (this->remainingDuration > 0) {
        int damage = (int) (this->damageSource->calculate(*source) * this->damageAmplifier->calculate(*source));
        target.takeDamage(damage);
    } else {
        this->remove(target);
    }
    this->remainingDuration--;
}

void DamageOverTimeEffect::remove(Unit& target) {}
