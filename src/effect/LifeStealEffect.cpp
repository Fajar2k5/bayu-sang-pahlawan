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
    cout << "Id: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    cout << "Level: " << this->level << endl;
    cout << "Effect Type: " << this->effectType << endl;
    cout << "Description: " << this->description << endl;
    cout << "Source: " << ((this->source != nullptr)? this->source->getName() : "No Source") << endl;
    cout << "Duration: " << this->duration << endl;
    cout << "Remaining Duration: " << this->remainingDuration << endl;
}

void LifeStealEffect::apply(Unit& target) {
    BattleLogs::addLog(target.getName() + " got " + this->getName());
}

void LifeStealEffect::onTick(Unit& target) {
    if (this->remainingDuration > 0) {
        int damage = 0;
        if (this->damageSource != nullptr) {
            damage = this->damageSource->calculate(*source);
        }
        if (this->damageAmplifier != nullptr) {
            damage = (int) (damage * this->damageAmplifier->calculate(*source));
        }
        BattleLogs::addLog(target.getName() + " took damage from " + this->getName());
        target.takeDamage(damage);
        if (source != nullptr) {
            BattleLogs::addLog(target.getName() + " got healed from " + this->getName());
            source->heal(damage * lifeStealPercentage);
        }
    } 
    this->remainingDuration--;
}

void LifeStealEffect::remove(Unit& target) {
    BattleLogs::addLog(target.getName() + " lost " + this->getName());
}

unique_ptr<Effect> LifeStealEffect::clone() const {
    return make_unique<LifeStealEffect>(*this);
}
