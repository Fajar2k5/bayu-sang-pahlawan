#include "../../include/modifier/ModifierCreator.hpp"
#include "../../include/modifier/ConstantSource.hpp"
#include "../../include/modifier/BasicDamageSource.hpp"
#include "../../include/modifier/AgilityAmplifier.hpp"
#include "../../include/modifier/IntelligenceAmplifier.hpp"
#include "../../include/modifier/StrengthAmplifier.hpp"

unique_ptr<ISource> ModifierCreator::createSource(FileReader &reader, const string& sourceType, bool& success) {
    if (sourceType == "constant") {
        int base;
        success &= reader.getNextInt(base);
        return make_unique<ConstantSource>(base);
    } else if (sourceType == "basicdamage") {
        double multiplier;
        success &= reader.getNextDouble(multiplier);
        return make_unique<BasicDamageSource>(multiplier);
    }
    return nullptr;
}
unique_ptr<IAmplifier> ModifierCreator::createAmplifier(FileReader &reader, const string& amplifierType, bool& success) {
    if (amplifierType == "agility") {
        double multiplier;
        success &= reader.getNextDouble(multiplier);
        return make_unique<AgilityAmplifier>(multiplier);
    } else if (amplifierType == "intelligence") {
        double multiplier;
        success &= reader.getNextDouble(multiplier);
        return make_unique<IntelligenceAmplifier>(multiplier);
    } else if (amplifierType == "strength") {
        double multiplier;
        success &= reader.getNextDouble(multiplier);
        return make_unique<StrengthAmplifier>(multiplier);
    }
    return nullptr;
}