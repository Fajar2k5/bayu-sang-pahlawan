#include "../../include/effect/EffectFactory.hpp"
#include "../../include/effect/InstantEffect.hpp"
#include "../../include/effect/DamageOverTimeEffect.hpp"
#include "../../include/effect/ManaDrainEffect.hpp"
#include "../../include/effect/LifeStealEffect.hpp"
#include "../../include/effect/AttributeEffect.hpp"
#include "../../include/effect/FlagEffect.hpp"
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
        } else if (effectType == "manadrain") {
            string sourceType, amplifierType;
            float manaStealPercentage;
            valid &= reader.getNextItem(sourceType);
            unique_ptr<ISource> source = ModifierCreator::createSource(reader, sourceType, valid);
            valid &= reader.getNextItem(amplifierType);
            unique_ptr<IAmplifier> amplifier = ModifierCreator::createAmplifier(reader, amplifierType, valid);
            valid &= reader.getNextFloat(manaStealPercentage);

            if (!valid) throw ConfigInvalidException(filePath);
            unique_ptr<Effect> effect = make_unique<ManaDrainEffect>(id, name, level, effectType, description, nullptr, duration, move(source), move(amplifier), manaStealPercentage);
            registerEffect(id, move(effect));
        } else if (effectType == "lifesteal") {
            string sourceType, amplifierType;
            float lifeStealPercentage;
            valid &= reader.getNextItem(sourceType);
            unique_ptr<ISource> source = ModifierCreator::createSource(reader, sourceType, valid);
            valid &= reader.getNextItem(amplifierType);
            unique_ptr<IAmplifier> amplifier = ModifierCreator::createAmplifier(reader, amplifierType, valid);
            valid &= reader.getNextFloat(lifeStealPercentage);

            if (!valid) throw ConfigInvalidException(filePath);
            unique_ptr<Effect> effect = make_unique<ManaDrainEffect>(id, name, level, effectType, description, nullptr, duration, move(source), move(amplifier), lifeStealPercentage);
            registerEffect(id, move(effect));
        } else if (effectType == "attribute") {
            string attributeName;
            int bonus;
            float multiplier;
            valid &= reader.getNextItem(attributeName);
            valid &= reader.getNextInt(bonus);
            valid &= reader.getNextFloat(multiplier);

            if (!valid) throw ConfigInvalidException(filePath);
            unique_ptr<Effect> effect = make_unique<AttributeEffect>(id, name, level, description, nullptr, duration, attributeName, bonus, multiplier);
            registerEffect(id, move(effect));
        } else if (effectType == "flag") {
            string flag;
            valid &= reader.getNextItem(flag);

            if (!valid) throw ConfigInvalidException(filePath);
            unique_ptr<Effect> effect = make_unique<FlagEffect>(id, name, level, description, nullptr, duration, flag);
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