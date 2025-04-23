#ifndef __INTELLIGENCEDAMAGEAMPLIFIER__HPP__
#define __INTELLIGENCEDAMAGEAMPLIFIER__HPP__

#include "IDamageAmplifier.hpp"

class IntelligenceDamageAmplifier : public IDamageAmplifier {
    public:
        IntelligenceDamageAmplifier();
        IntelligenceDamageAmplifier(double multiplier);
        virtual int calculate(const Unit& target);
};

#endif