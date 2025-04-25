#ifndef __INTELLIGENCEDAMAGEAMPLIFIER__HPP__
#define __INTELLIGENCEDAMAGEAMPLIFIER__HPP__

#include "IDamageAmplifier.hpp"

class IntelligenceDamageAmplifier : public IDamageAmplifier {
    protected:
        double multiplier;
    public:
        IntelligenceDamageAmplifier();
        IntelligenceDamageAmplifier(double multiplier);
        virtual double calculate(const Unit& target);
};

#endif