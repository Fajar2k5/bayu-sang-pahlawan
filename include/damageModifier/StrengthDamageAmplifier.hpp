#ifndef __STRENGTHDAMAGEAMPLIFIER__HPP__
#define __STRENGTHDAMAGEAMPLIFIER__HPP__

#include "IDamageAmplifier.hpp"

class StrengthDamageAmplifier : public IDamageAmplifier {
    protected:
        double multiplier;
    public:
        StrengthDamageAmplifier();
        StrengthDamageAmplifier(double multiplier);
        virtual double calculate(const Unit& target);
};

#endif