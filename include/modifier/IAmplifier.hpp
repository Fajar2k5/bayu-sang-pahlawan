#ifndef __IAMPLIFIER__HPP__
#define __IAMPLIFIER__HPP__

class IAmplifier {
public:
    virtual double calculate(const Unit& target) = 0;
};

#endif