#include "../../include/damageModifier/StrengthDamageAmplifier.hpp"

StrengthDamageAmplifier::StrengthDamageAmplifier() : IDamageAmplifier() {}
StrengthDamageAmplifier::StrengthDamageAmplifier(double multiplier) : IDamageAmplifier(), multiplier(multiplier) {}

double StrengthDamageAmplifier::calculate(const Unit& target) {
    return target.getStats().getStrength().calculateValue() * multiplier;
}