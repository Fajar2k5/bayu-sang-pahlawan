#ifndef __SKILLREGISTRY__HPP__
#define __SKILLREGISTRY__HPP__

#include "Skill.hpp"
#include "../config/FileReader.hpp"
#include "../modifier/ModifierCreator.hpp"
#include "../effect/EffectFactory.hpp"
#include <memory>
#include <unordered_map>
using namespace std;

class SkillRegistry {
private:
    static unordered_map<string, shared_ptr<Skill>>& getRegistry();
public:
    static void registerSkill(const string& skillId, shared_ptr<Skill> prototype);
    static void registerSkillFromFile(const string& filePath);
    static vector<pair<string, string>> getAllSkills();
    static shared_ptr<Skill> getSkill(const string& skillId);
};

#endif