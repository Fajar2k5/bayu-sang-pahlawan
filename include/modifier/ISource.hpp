#ifndef __ISOURCE__HPP__
#define __ISOURCE__HPP__

class ISource {
public:
    virtual int calculate(const Unit& target) = 0;
};

#endif