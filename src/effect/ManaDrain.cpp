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
    Effect::display();
}

void ManaDrainEffect::apply(Unit& target) {}

void ManaDrainEffect::onTick(Unit& target) {
    if (this->remainingDuration > 0) {
        int manaAmount = (int) (this->manaSource->calculate(*source) * this->manaAmplifier->calculate(*source) * this->level);
        target.restoreMana(-manaAmount);
        source->restoreMana(manaAmount * manaStealPercentage);
    } 
    this->remainingDuration--;
}

void ManaDrainEffect::remove(Unit& target) {}

unique_ptr<Effect> ManaDrainEffect::clone() const {
    return make_unique<ManaDrainEffect>(*this);
}
