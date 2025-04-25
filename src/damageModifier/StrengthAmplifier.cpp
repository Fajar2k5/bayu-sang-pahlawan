#include "../../include/modifier/StrengthAmplifier.hpp"

StrengthAmplifier::StrengthAmplifier() : IAmplifier() {}
StrengthAmplifier::StrengthAmplifier(double multiplier) : IAmplifier(), multiplier(multiplier) {}

double StrengthAmplifier::calculate(const Unit& target) {
    return target.getStats().getStrength().calculateValue() * multiplier;
}