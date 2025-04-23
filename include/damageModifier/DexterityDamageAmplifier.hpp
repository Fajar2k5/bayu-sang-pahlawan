#ifndef __DEXTERITYDAMAGEAMPLIFIER__HPP__
#define __DEXTERITYDAMAGEAMPLIFIER__HPP__

#include "IDamageAmplifier.hpp"

class DexterityDamageAmplifier : public IDamageAmplifier {
    public:
        DexterityDamageAmplifier();
        DexterityDamageAmplifier(double multiplier);
        virtual int calculate(const Unit& target);
};

#endif