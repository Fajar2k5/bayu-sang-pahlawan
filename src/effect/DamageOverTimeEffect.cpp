#include "../../include/effect/DamageOverTimeEffect.hpp"

DamageOverTimeEffect::DamageOverTimeEffect() : Effect() {
    this->effectType = "dos";
    this->damageSource = nullptr;
    this->damageAmplifier = nullptr;
}

DamageOverTimeEffect::DamageOverTimeEffect(string id, string name, int level, string effectType, string description, Unit* source, int duration, 
        unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier) : Effect(id, name, level, effectType, description, source, duration) {
    this->effectType = "dos";
    this->damageSource = move(damageSource);
    this->damageAmplifier = move(damageAmplifier);
}

DamageOverTimeEffect::DamageOverTimeEffect(const DamageOverTimeEffect& other) : Effect(other) {
    this->effectType = "dos";
    this->damageSource = (other.damageSource ? other.damageSource->clone() : nullptr);
    this->damageAmplifier = (other.damageAmplifier ? other.damageAmplifier->clone() : nullptr);
}

DamageOverTimeEffect::~DamageOverTimeEffect() {}

DamageOverTimeEffect& DamageOverTimeEffect::operator=(const DamageOverTimeEffect& other) {
    this->Effect::operator=(other);
    this->damageSource = (other.damageSource ? other.damageSource->clone() : nullptr);
    this->damageAmplifier = (other.damageAmplifier ? other.damageAmplifier->clone() : nullptr);
    return *this;
}

void DamageOverTimeEffect::display() const {
    Effect::display();
}

void DamageOverTimeEffect::apply(Unit& target) {}

void DamageOverTimeEffect::onTick(Unit& target) {
    if (this->remainingDuration > 0) {
        int damage = (int) (this->damageSource->calculate(*source) * this->damageAmplifier->calculate(*source) * this->level);
        target.takeDamage(damage);
    } 
    this->remainingDuration--;
}

void DamageOverTimeEffect::remove(Unit& target) {}

unique_ptr<Effect> DamageOverTimeEffect::clone() const {
    return make_unique<DamageOverTimeEffect>(*this);
}
