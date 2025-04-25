#ifndef __AGILITYDAMAGEAMPLIFIER__HPP__
#define __AGILITYDAMAGEAMPLIFIER__HPP__

#include "IDamageAmplifier.hpp"

class AgilityDamageAmplifier : public IDamageAmplifier {
    protected:
        double multiplier;
    public:
        AgilityDamageAmplifier();
        AgilityDamageAmplifier(double multiplier);
        virtual double calculate(const Unit& target);
};

#endif