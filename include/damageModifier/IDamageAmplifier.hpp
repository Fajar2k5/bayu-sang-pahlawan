#ifndef __IDAMAGEAMPLIFIER__HPP__
#define __IDAMAGEAMPLIFIER__HPP__

class IDamageAmplifier {
public:
    virtual double calculate(const Unit& target) = 0;
};

#endif