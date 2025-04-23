#include "../../include/damageModifier/UnitBasicDamageSource.hpp"

UnitBasicDamageSource::UnitBasicDamageSource() : IDamageSource(), multiplier(1) { }
UnitBasicDamageSource::UnitBasicDamageSource(double multiplier) : IDamageSource(), multiplier(multiplier) { }

int UnitBasicDamageSource::calculate(const Unit& target) {
    return target.getAttackDamage().calculateValue() * multiplier;
}
