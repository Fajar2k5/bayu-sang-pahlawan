#ifndef __IAMPLIFIER__HPP__
#define __IAMPLIFIER__HPP__

#include <memory>
#include "../unit/unit.hpp"
using namespace std;

class IAmplifier {
public:
    virtual double calculate(Unit& target) = 0;
    virtual unique_ptr<IAmplifier> clone() const = 0;
};

#endif