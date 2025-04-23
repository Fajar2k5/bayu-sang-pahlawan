#ifndef __CONSTANTDAMAGESOURCE__HPP__
#define __CONSTANTDAMAGESOURCE__HPP__

#include "IDamageSource.hpp"

class ConstantDamageSource : public IDamageSource {
protected:
    int base;
    
public:
    ConstantDamageSource();
    ConstantDamageSource(int base);
    virtual void calculate(const Unit& target);
};

#endif