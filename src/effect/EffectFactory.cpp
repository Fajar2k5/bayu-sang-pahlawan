#include "../../include/effect/EffectFactory.hpp"

unordered_map<string, unique_ptr<Effect>&> EffectFactory::getRegistry() {
    static unordered_map<string, unique_ptr<Effect>&> registry;
    return registry;
}

void EffectFactory::registerEffect(const string& effectId, unique_ptr<Effect>& prototype) {
    getRegistry()[effectId] = move(prototype);
}

unique_ptr<Effect> EffectFactory::createEffect(const string& effectName, int level) {
    auto it = getRegistry().find(effectName);
    if (it != getRegistry().end()) {
        auto clone = it->second->clone();
        clone->setLevel(level);
        return clone;
    }
    return nullptr;
}