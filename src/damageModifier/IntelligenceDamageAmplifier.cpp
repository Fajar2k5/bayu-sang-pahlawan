#include "../../include/damageModifier/IntelligenceDamageAmplifier.hpp"

IntelligenceDamageAmplifier::IntelligenceDamageAmplifier() : IDamageAmplifier() {}
IntelligenceDamageAmplifier::IntelligenceDamageAmplifier(double multiplier) : IDamageAmplifier(multiplier) {}

double IntelligenceDamageAmplifier::calculate(const Unit& target) {
    return target.getStats().getIntelligence().calculateValue() * multiplier;
}