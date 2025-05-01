#include "../../include/effect/EffectFactory.hpp"
#include "../../include/effect/InstantEffect.hpp"
#include "../../include/effect/DamageOverTimeEffect.hpp"
#include "../../include/config/FileReader.hpp"
#include "../../include/modifier/ModifierCreator.hpp"
#include "../../include/config/ConfigExceptions.hpp"
#include "../../include/effect/EffectExceptions.hpp"

unordered_map<string, unique_ptr<Effect>>& EffectFactory::getRegistry() {
    static unordered_map<string, unique_ptr<Effect>> registry;
    return registry;
}

void EffectFactory::registerEffect(const string& effectId, unique_ptr<Effect> prototype) {
    if (getRegistry().find(effectId) != getRegistry().end()) {
        throw EffectAlreadyExistsException(effectId);
    }
    getRegistry()[effectId] = move(prototype);
}

void EffectFactory::registerEffectFromFile(const string& filePath) {
    FileReader reader(filePath);

    string id, name, effectType, description;
    int level, duration;
    while (true) {
        bool valid = reader.getNextItem(id);
        valid &= reader.getNextQuotedString(name);
        valid &= reader.getNextInt(level);
        valid &= reader.getNextItem(effectType);
        valid &= reader.getNextQuotedString(description);
        valid &= reader.getNextInt(duration);

        if (effectType == "instant") {
            int healthAddition, manaAddition;
            valid &= reader.getNextInt(healthAddition);
            valid &= reader.getNextInt(manaAddition);

            if (!valid) throw ConfigInvalidException(filePath);
            unique_ptr<Effect> effect = make_unique<InstantEffect>(id, name, level, description, nullptr, duration, healthAddition, manaAddition);
            registerEffect(id, move(effect));
        } else if (effectType == "dos") {
            string sourceType, amplifierType;
            valid &= reader.getNextItem(sourceType);
            unique_ptr<ISource> source = ModifierCreator::createSource(reader, sourceType, valid);
            valid &= reader.getNextItem(amplifierType);
            unique_ptr<IAmplifier> amplifier = ModifierCreator::createAmplifier(reader, amplifierType, valid);

            if (!valid) throw ConfigInvalidException(filePath);
            unique_ptr<Effect> effect = make_unique<DamageOverTimeEffect>(id, name, level, effectType, description, nullptr, duration, move(source), move(amplifier));
            registerEffect(id, move(effect));
        }

        if (!reader.getNextLine()) break;
    }
}

unique_ptr<Effect> EffectFactory::createEffect(const string& effectId, int level) {
    auto it = getRegistry().find(effectId);
    if (it == getRegistry().end()) {
        throw EffectNotFoundException(effectId);
    }
    auto clone = it->second->clone();
    clone->setLevel(level);
    return clone;
}