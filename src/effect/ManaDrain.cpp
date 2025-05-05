#include "../../include/effect/ManaDrainEffect.hpp"

ManaDrainEffect::ManaDrainEffect() : Effect() {
    this->effectType = "dos";
    this->manaSource = nullptr;
    this->manaAmplifier = nullptr;
    this->manaStealPercentage = 0;
}

ManaDrainEffect::ManaDrainEffect(string id, string name, int level, string effectType, string description, Unit* source, int duration, 
        unique_ptr<ISource> manaSource, unique_ptr<IAmplifier> manaAmplifier, float manaStealPercentage) : Effect(id, name, level, effectType, description, source, duration) {
    this->effectType = "dos";
    this->manaSource = move(manaSource);
    this->manaAmplifier = move(manaAmplifier);
    this->manaStealPercentage = manaStealPercentage;
}

ManaDrainEffect::ManaDrainEffect(const ManaDrainEffect& other) : Effect(other) {
    this->effectType = "dos";
    this->manaSource = (other.manaSource ? other.manaSource->clone() : nullptr);
    this->manaAmplifier = (other.manaAmplifier ? other.manaAmplifier->clone() : nullptr);
    this->manaStealPercentage = other.manaStealPercentage;
}

ManaDrainEffect::~ManaDrainEffect() {}

ManaDrainEffect& ManaDrainEffect::operator=(const ManaDrainEffect& other) {
    this->Effect::operator=(other);
    this->manaSource = (other.manaSource ? other.manaSource->clone() : nullptr);
    this->manaAmplifier = (other.manaAmplifier ? other.manaAmplifier->clone() : nullptr);
    this->manaStealPercentage = other.manaStealPercentage;
    return *this;
}

void ManaDrainEffect::display() const {
    cout << "Id: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    cout << "Level: " << this->level << endl;
    cout << "Effect Type: " << this->effectType << endl;
    cout << "Description: " << this->description << endl;
    cout << "Source: " << ((this->source != nullptr)? this->source->getName() : "No Source") << endl;
    cout << "Duration: " << this->duration << endl;
    cout << "Remaining Duration: " << this->remainingDuration << endl;
}

void ManaDrainEffect::apply(Unit& target) {
    BattleLogs::addLog(target.getName() + " got " + this->getName());
}

void ManaDrainEffect::onTick(Unit& target) {
    if (this->remainingDuration > 0) {
        int manaAmount = 0;
        if (this->manaSource != nullptr) {
            manaAmount = this->manaSource->calculate(*source);
        }
        if (this->manaAmplifier != nullptr) {
            manaAmount = (int) (manaAmount * this->manaAmplifier->calculate(*source));
        }
        BattleLogs::addLog(target.getName() + " lost mana from " + this->getName());
        target.restoreMana(-manaAmount);
        if (source != nullptr) {
            BattleLogs::addLog(target.getName() + " got mana from " + this->getName());
            source->restoreMana(manaAmount * manaStealPercentage);
        }
    } 
    this->remainingDuration--;
}

void ManaDrainEffect::remove(Unit& target) {
    BattleLogs::addLog(target.getName() + " lost " + this->getName());
}

unique_ptr<Effect> ManaDrainEffect::clone() const {
    return make_unique<ManaDrainEffect>(*this);
}
