#ifndef __IDAMAGEAMPLIFIER__HPP__
#define __IDAMAGEAMPLIFIER__HPP__

class IDamageAmplifier {
protected:
    double multiplier;

public:
    IDamageAmplifier();
    IDamageAmplifier(double multiplier);
    virtual int calculate(const Unit& target) = 0;
};

#endif