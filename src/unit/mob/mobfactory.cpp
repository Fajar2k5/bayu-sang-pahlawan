#include "../../../include/unit/mob/mobfactory.hpp"
#include "../../../include/config/ConfigExceptions.hpp"

map<string, BasicMob> MobFactory::basicMobRegistry;
map<string, BossMob> MobFactory::bossMobRegistry;

vector<std::string> MobFactory::getAllBasicMobNames() {
    std::vector<std::string> names;
    for (const auto& pair : basicMobRegistry) names.push_back(pair.first);
    return names;
}

vector<std::string> MobFactory::getAllBossMobNames() {
    std::vector<std::string> names;
    for (const auto& pair : bossMobRegistry) names.push_back(pair.first);
    return names;
}

void MobFactory::registerMobsFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string name, mobType;
    int maxHealth, maxMana, healthRegen, manaRegen, attackDamage, str, dex, intel, healValue, expDrop;
    float defense;

    while (true) {
        bool valid = reader.getNextQuotedString(name);
        valid &= reader.getNextItem(mobType);
        valid &= reader.getNextInt(maxHealth);
        valid &= reader.getNextInt(maxMana);
        valid &= reader.getNextInt(healthRegen);
        valid &= reader.getNextInt(manaRegen);
        valid &= reader.getNextInt(attackDamage);
        valid &= reader.getNextInt(str);
        valid &= reader.getNextInt(dex);
        valid &= reader.getNextInt(intel);
        valid &= reader.getNextInt(healValue);
        valid &= reader.getNextInt(expDrop);
        valid &= reader.getNextFloat(defense);
        vector<string> skillIds = reader.getNextStringList();

        if (!valid) throw ConfigInvalidException(filePath);
        vector<Skill*> skills;
        for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
            skills.push_back(SkillRegistry::getSkill(*it).get());
        }
        if (mobType == "Basic") {
            registerBasicMob(name, BasicMob(name, 1, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, defense, str, dex, intel, vector<Skill*>(), 'E', healValue, expDrop));
        } else if (mobType == "Boss") {
            registerBossMob(name, BossMob(name, 1, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, defense, str, dex, intel, vector<Skill*>(), 'E', healValue, expDrop));
        }

        if (!reader.getNextLine()) break;
    }
}

void MobFactory::registerMobLootsFromFile(const std::string& filePath) {
    FileReader reader(filePath);

    string mobName, itemId;
    double chance;
    while (true) {
        bool valid = reader.getNextQuotedString(mobName);
        valid &= reader.getNextItem(itemId);
        valid &= reader.getNextDouble(chance);

        if (!valid) throw ConfigInvalidException(filePath);
        if (basicMobRegistry.find(mobName) != basicMobRegistry.end()) {
            basicMobRegistry.at(mobName).addLoot(itemId, chance);
        } else if (bossMobRegistry.find(mobName) != bossMobRegistry.end()) {
            bossMobRegistry.at(mobName).addLoot(itemId, chance);
        }

        if (!reader.getNextLine()) break;
    }
}

void MobFactory::registerBasicMob(const std::string& name, BasicMob mob) {
    basicMobRegistry[name] = mob;
}

BasicMob MobFactory::createBasicMob(const std::string& name) {
    BasicMob mob = basicMobRegistry.at(name);
    return mob;
}

BasicMob MobFactory::createRandomBasicMob() {
    srand(time(0));
    int randomIdx = rand() % basicMobRegistry.size();
    return basicMobRegistry.at(getAllBasicMobNames().at(randomIdx));
}

void MobFactory::registerBossMob(const std::string& name, BossMob mob) {
    bossMobRegistry[name] = mob;
}

BossMob MobFactory::createBossMob(const std::string& name) {
    BossMob mob = bossMobRegistry.at(name);
    return mob;
}

BossMob MobFactory::createRandomBossMob() {
    srand(time(0));
    int randomIdx = rand() % bossMobRegistry.size();
    return bossMobRegistry.at(getAllBossMobNames().at(randomIdx));
}