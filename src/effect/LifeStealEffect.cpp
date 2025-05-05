#include "../../include/effect/LifeStealEffect.hpp"

LifeStealEffect::LifeStealEffect() : Effect() {
    this->effectType = "dos";
    this->damageSource = nullptr;
    this->damageAmplifier = nullptr;
    this->lifeStealPercentage = 0;
}

LifeStealEffect::LifeStealEffect(string id, string name, int level, string effectType, string description, Unit* source, int duration, 
        unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier, float lifeStealPercentage) : Effect(id, name, level, effectType, description, source, duration) {
    this->effectType = "dos";
    this->damageSource = move(damageSource);
    this->damageAmplifier = move(damageAmplifier);
    this->lifeStealPercentage = lifeStealPercentage;
}

LifeStealEffect::LifeStealEffect(const LifeStealEffect& other) : Effect(other) {
    this->effectType = "dos";
    this->damageSource = (other.damageSource ? other.damageSource->clone() : nullptr);
    this->damageAmplifier = (other.damageAmplifier ? other.damageAmplifier->clone() : nullptr);
    this->lifeStealPercentage = other.lifeStealPercentage;
}

LifeStealEffect::~LifeStealEffect() {}

LifeStealEffect& LifeStealEffect::operator=(const LifeStealEffect& other) {
    this->Effect::operator=(other);
    this->damageSource = (other.damageSource ? other.damageSource->clone() : nullptr);
    this->damageAmplifier = (other.damageAmplifier ? other.damageAmplifier->clone() : nullptr);
    this->lifeStealPercentage = other.lifeStealPercentage;
    return *this;
}

void LifeStealEffect::display() const {
    Effect::display();
}

void LifeStealEffect::apply(Unit& target) {}

void LifeStealEffect::onTick(Unit& target) {
    if (this->remainingDuration > 0) {
        int damage = (int) (this->damageSource->calculate(*source) * this->damageAmplifier->calculate(*source) * this->level);
        target.takeDamage(damage);
        source->heal(damage * lifeStealPercentage);
    } 
    this->remainingDuration--;
}

void LifeStealEffect::remove(Unit& target) {}

unique_ptr<Effect> LifeStealEffect::clone() const {
    return make_unique<LifeStealEffect>(*this);
}
