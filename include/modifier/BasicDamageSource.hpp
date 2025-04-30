#ifndef __BASICDAMAGESOURCE__HPP__
#define __BASICDAMAGESOURCE__HPP__

#include "ISource.hpp"
#include "../unit/unit.hpp"

class BasicDamageSource : public ISource {
protected:
    double multiplier;
    
public:
    BasicDamageSource();
    BasicDamageSource(double multiplier);
    virtual int calculate(Unit& target);
    virtual unique_ptr<ISource> clone() const;
};

#endif