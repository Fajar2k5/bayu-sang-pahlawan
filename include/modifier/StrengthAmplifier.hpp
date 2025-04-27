#ifndef __STRENGTHAMPLIFIER__HPP__
#define __STRENGTHAMPLIFIER__HPP__

#include "IAmplifier.hpp"

class StrengthAmplifier : public IAmplifier {
    protected:
        double multiplier;
    public:
        StrengthAmplifier();
        StrengthAmplifier(double multiplier);
        virtual double calculate(const Unit& target);
        virtual unique_ptr<IAmplifier> clone() const;
};

#endif