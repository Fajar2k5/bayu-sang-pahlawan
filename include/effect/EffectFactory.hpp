#ifndef __EFFECTFACTORY__HPP__
#define __EFFECTFACTORY__HPP__

#include "Effect.hpp"
#include <string>
#include <memory>
#include <unordered_map>

using namespace std;

class EffectFactory {
private:
    static unordered_map<string, unique_ptr<Effect>>& getRegistry();
public:
    static void registerEffect(const string& effectId, unique_ptr<Effect> prototype);
    static void registerEffectFromFile(const string& filePath);
    static unique_ptr<Effect> createEffect(const string& effectName, int level);
};

#endif