#include "../../include/modifier/StrengthAmplifier.hpp"

StrengthAmplifier::StrengthAmplifier() : IAmplifier() {}
StrengthAmplifier::StrengthAmplifier(double multiplier) : IAmplifier(), multiplier(multiplier) {}

double StrengthAmplifier::calculate(const Unit& target) {
    return target.getStats().getStrength().calculateValue() * multiplier;
}

unique_ptr<IAmplifier> StrengthAmplifier::clone() const {
    return make_unique<StrengthAmplifier>(*this);
}