#ifndef __IAMPLIFIER__HPP__
#define __IAMPLIFIER__HPP__

#include "unit.hpp"
#include <memory>
using namespace std;

class IAmplifier {
public:
    virtual double calculate(const Unit& target) = 0;
    virtual unique_ptr<IAmplifier> clone() const = 0;
};

#endif