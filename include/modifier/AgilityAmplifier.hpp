#ifndef __AGILITYAMPLIFIER__HPP__
#define __AGILITYAMPLIFIER__HPP__

#include "IAmplifier.hpp"

class AgilityAmplifier : public IAmplifier {
    protected:
        double multiplier;
    public:
        AgilityAmplifier();
        AgilityAmplifier(double multiplier);
        virtual double calculate(const Unit& target);
        virtual unique_ptr<IAmplifier> clone() const;
};

#endif