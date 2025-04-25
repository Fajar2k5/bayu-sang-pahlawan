#include "../../include/damageModifier/DexterityDamageAmplifier.hpp"

DexterityDamageAmplifier::DexterityDamageAmplifier() : IDamageAmplifier() {}
DexterityDamageAmplifier::DexterityDamageAmplifier(double multiplier) : IDamageAmplifier(), multiplier(multiplier) {}

double DexterityDamageAmplifier::calculate(const Unit& target) {
    return target.getStats().getDexterity().calculateValue() * multiplier;
}