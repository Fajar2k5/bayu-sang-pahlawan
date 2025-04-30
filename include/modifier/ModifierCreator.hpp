#ifndef __MODIFIERCREATOR__HPP__
#define __MODIFIERCREATOR__HPP__

#include <memory>
#include "../unit/unit.hpp"
#include "../config/FileReader.hpp"
#include "ISource.hpp"
#include "IAmplifier.hpp"
using namespace std;

class ModifierCreator {
public:
    static unique_ptr<ISource> createSource(FileReader &reader, const string& sourceType, bool& success);
    static unique_ptr<IAmplifier> createAmplifier(FileReader &reader, const string& amplifierType, bool& success);
};

#endif