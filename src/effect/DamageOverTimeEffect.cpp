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
        cout << "Id: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    cout << "Level: " << this->level << endl;
    cout << "Effect Type: " << this->effectType << endl;
    cout << "Description: " << this->description << endl;
    cout << "Source: " << ((this->source != nullptr)? this->source->getName() : "No Source") << endl;
    cout << "Duration: " << this->duration << endl;
    cout << "Remaining Duration: " << this->remainingDuration << endl;
}

void DamageOverTimeEffect::apply(Unit& target) {
    BattleLogs::addLog(target.getName() + " got " + this->getName());
}

void DamageOverTimeEffect::onTick(Unit& target) {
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
    } 
    this->remainingDuration--;
}

void DamageOverTimeEffect::remove(Unit& target) {
    BattleLogs::addLog(target.getName() + " lost " + this->getName());
}

unique_ptr<Effect> DamageOverTimeEffect::clone() const {
    return make_unique<DamageOverTimeEffect>(*this);
}
