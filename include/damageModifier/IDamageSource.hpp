#ifndef __IDAMAGESOURCE__HPP__
#define __IDAMAGESOURCE__HPP__

class IDamageSource {
public:
    virtual int calculate(const Unit& target) = 0;
};

#endif