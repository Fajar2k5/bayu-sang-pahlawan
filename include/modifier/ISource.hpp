#ifndef __ISOURCE__HPP__
#define __ISOURCE__HPP__

#include <memory>
#include "../unit/unit.hpp"
using namespace std;

class ISource {
public:
    virtual int calculate(Unit& target) = 0;
    virtual unique_ptr<ISource> clone() const = 0;
};

#endif