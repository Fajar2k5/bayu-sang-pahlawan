#ifndef __CONSTANTSOURCE__HPP__
#define __CONSTANTSOURCE__HPP__

#include "ISource.hpp"

class ConstantSource : public ISource {
protected:
    int base;
    
public:
    ConstantSource();
    ConstantSource(int base);
    virtual int calculate(const Unit& target);
    virtual unique_ptr<ISource> clone() const;
};

#endif