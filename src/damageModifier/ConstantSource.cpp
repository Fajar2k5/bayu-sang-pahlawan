#include "../../include/Modifier/ConstantSource.hpp"

ConstantSource::ConstantSource() : ISource(), base(0) {}
ConstantSource::ConstantSource(int base) : ISource(), base(base) {} 

int ConstantSource::calculate(const Unit& target) {
    return base;
}
