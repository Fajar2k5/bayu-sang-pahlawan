#include "../../include/Modifier/UnitBasicSource.hpp"

UnitBasicSource::UnitBasicSource() : ISource(), multiplier(1) { }
UnitBasicSource::UnitBasicSource(double multiplier) : ISource(), multiplier(multiplier) { }

int UnitBasicSource::calculate(const Unit& target) {
    return target.getAttack().calculateValue() * multiplier;
}

unique_ptr<ISource> UnitBasicSource::clone() const {
    return make_unique<UnitBasicSource>(*this);
}