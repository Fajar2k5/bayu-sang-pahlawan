#ifndef __UNITBASICDAMAGESOURCE__HPP__
#define __UNITBASICDAMAGESOURCE__HPP__

#include "IDamageSource.hpp"

class UnitBasicDamageSource : public IDamageSource {
protected:
    double multiplier;
    
public:
    UnitBasicDamageSource();
    UnitBasicDamageSource(double multiplier);
    virtual void calculate(const Unit& target);
};

#endif