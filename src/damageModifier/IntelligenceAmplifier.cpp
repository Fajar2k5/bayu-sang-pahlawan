#include "../../include/modifier/IntelligenceAmplifier.hpp"

IntelligenceAmplifier::IntelligenceAmplifier() : IAmplifier() {}
IntelligenceAmplifier::IntelligenceAmplifier(double multiplier) : IAmplifier(), multiplier(multiplier) {}

double IntelligenceAmplifier::calculate(const Unit& target) {
    return target.getStats().getIntelligence().calculateValue() * multiplier;
}