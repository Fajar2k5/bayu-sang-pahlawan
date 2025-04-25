#include "../../include/damageModifier/AgilityDamageAmplifier.hpp"

AgilityDamageAmplifier::AgilityDamageAmplifier() : IDamageAmplifier() {}
AgilityDamageAmplifier::AgilityDamageAmplifier(double multiplier) : IDamageAmplifier(), multiplier(multiplier) {}

double AgilityDamageAmplifier::calculate(const Unit& target) {
    return target.getStats().getAgility().calculateValue() * multiplier;
}