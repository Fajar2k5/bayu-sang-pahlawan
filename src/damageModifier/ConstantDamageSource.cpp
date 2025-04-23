#include "../../include/damageModifier/ConstantDamageSource.hpp"

ConstantDamageSource::ConstantDamageSource() : IDamageSource(), base(0) {}
ConstantDamageSource::ConstantDamageSource(int base) : IDamageSource(), base(base) {} 

int ConstantDamageSource::calculate(const Unit& target) {
    return base;
}
