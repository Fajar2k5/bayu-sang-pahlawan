#ifndef __ISOURCE__HPP__
#define __ISOURCE__HPP__

#include "unit.hpp"
#include <memory>
using namespace std;

class ISource {
public:
    virtual int calculate(const Unit& target) = 0;
    virtual unique_ptr<ISource> clone() const = 0;
};

#endif