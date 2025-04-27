#ifndef __INTELLIGENCEAMPLIFIER__HPP__
#define __INTELLIGENCEAMPLIFIER__HPP__

#include "IAmplifier.hpp"

class IntelligenceAmplifier : public IAmplifier {
    protected:
        double multiplier;
    public:
        IntelligenceAmplifier();
        IntelligenceAmplifier(double multiplier);
        virtual double calculate(const Unit& target);
        virtual unique_ptr<IAmplifier> clone() const;
};

#endif