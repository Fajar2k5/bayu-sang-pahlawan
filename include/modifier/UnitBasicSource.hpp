#ifndef __UNITBASICSOURCE__HPP__
#define __UNITBASICSOURCE__HPP__

#include "ISource.hpp"

class UnitBasicSource : public ISource {
protected:
    double multiplier;
    
public:
    UnitBasicSource();
    UnitBasicSource(double multiplier);
    virtual int calculate(const Unit& target);
    virtual unique_ptr<ISource> clone() const;
};

#endif