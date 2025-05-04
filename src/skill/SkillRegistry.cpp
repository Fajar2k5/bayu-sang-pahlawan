#include "../../include/skill/SkillRegistry.hpp"
#include "../../include/skill/SkillExceptions.hpp"
#include "../../include/config/ConfigExceptions.hpp"

unordered_map<string, shared_ptr<Skill>>& SkillRegistry::getRegistry() {
    static unordered_map<string, shared_ptr<Skill>> registry;
    return registry;
}

void SkillRegistry::registerSkill(const string& skillId, shared_ptr<Skill> skill) {
    if (getRegistry().find(skillId) != getRegistry().end()) throw SkillAlreadyExistsException(skillId);
    getRegistry()[skillId] = skill;
}

void SkillRegistry::registerSkillFromFile(const string& filePath) {
    FileReader fileReader(filePath);
    
    string id, name, targetType, description, sourceType, amplifierType;
    int manaCost, masteryCost;
    while (true) {
        bool valid = fileReader.getNextItem(id);
        valid &= fileReader.getNextQuotedString(name);
        valid &= fileReader.getNextItem(targetType);
        valid &= fileReader.getNextQuotedString(description);
        valid &= fileReader.getNextInt(manaCost);
        valid &= fileReader.getNextInt(masteryCost);
        valid &= fileReader.getNextItem(sourceType);
        unique_ptr<ISource> source = ModifierCreator::createSource(fileReader, sourceType, valid);
        valid &= fileReader.getNextItem(amplifierType);
        unique_ptr<IAmplifier> amplifier = ModifierCreator::createAmplifier(fileReader, amplifierType, valid);
        vector<pair<string, double>> effects = fileReader.getNextStringDoublePairs(valid);
        if (!valid) throw ConfigInvalidException(filePath);
        vector<pair<unique_ptr<Effect>, double>> effectChances;
        for (auto it = effects.begin(); it != effects.end(); ++it) {
            effectChances.push_back(pair(EffectFactory::createEffect(it->first, 1), it->second));
        }
        shared_ptr<Skill> skill = make_shared<Skill>(id, name, targetType, description, manaCost, masteryCost, move(source), move(amplifier), move(effectChances));
        registerSkill(id, skill);

        if (!fileReader.getNextLine()) break;
    }
}

vector<pair<string, string>> SkillRegistry::getAllSkills() {
    vector<pair<string, string>> skills;
    for (auto it = getRegistry().begin(); it != getRegistry().end(); ++it) {
        skills.push_back(pair(it->first, it->second->getName()));
    }
    return skills;
}

shared_ptr<Skill> SkillRegistry::getSkill(const string& skillId) {
    if (getRegistry().find(skillId) == getRegistry().end()) throw SkillNotFoundException(skillId);
    return getRegistry()[skillId];
}