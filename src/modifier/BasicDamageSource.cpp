#include "../../include/Modifier/BasicDamageSource.hpp"

BasicDamageSource::BasicDamageSource() : ISource(), multiplier(1) { }
BasicDamageSource::BasicDamageSource(double multiplier) : ISource(), multiplier(multiplier) { }

int BasicDamageSource::calculate(Unit& target) {
    return target.getattackDamage().calculateValue() * multiplier;
}

unique_ptr<ISource> BasicDamageSource::clone() const {
    return make_unique<BasicDamageSource>(*this);
}