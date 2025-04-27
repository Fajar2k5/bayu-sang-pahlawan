#include "../../include/modifier/AgilityAmplifier.hpp"

AgilityAmplifier::AgilityAmplifier() : IAmplifier() {}
AgilityAmplifier::AgilityAmplifier(double multiplier) : IAmplifier(), multiplier(multiplier) {}

double AgilityAmplifier::calculate(const Unit& target) {
    return target.getStats().getAgility().calculateValue() * multiplier;
}

unique_ptr<IAmplifier> AgilityAmplifier::clone() const {
    return make_unique<AgilityAmplifier>(*this);
}