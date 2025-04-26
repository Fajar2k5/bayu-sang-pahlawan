#include "../../include/modifier/IntelligenceAmplifier.hpp"

IntelligenceAmplifier::IntelligenceAmplifier() : IAmplifier() {}
IntelligenceAmplifier::IntelligenceAmplifier(double multiplier) : IAmplifier(), multiplier(multiplier) {}

double IntelligenceAmplifier::calculate(const Unit& target) {
    return target.getStats().getIntelligence().calculateValue() * multiplier;
}

unique_ptr<IAmplifier> IntelligenceAmplifier::clone() const {
    return make_unique<IntelligenceAmplifier>(*this);
}