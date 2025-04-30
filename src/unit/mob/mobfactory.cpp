#include "../../../include/unit/mob/mobfactory.hpp"

MobFactory::MobFactory() {}

MobFactory::~MobFactory() {
}


vector<std::string> MobFactory::getAllBasicMobNames() const {
    std::vector<std::string> names;
    for (const auto& pair : basicMobRegistry) names.push_back(pair.first);
    return names;
}

vector<std::string> MobFactory::getAllBossMobNames() const {
    std::vector<std::string> names;
    for (const auto& pair : bossMobRegistry) names.push_back(pair.first);
    return names;
}

void MobFactory::registerBasicMob(const std::string& name, BasicMob mob) {
    basicMobRegistry[name] = mob;
}

void MobFactory::registerBossMob(const std::string& name, BossMob mob) {
    bossMobRegistry[name] = mob;
}

BasicMob MobFactory::createBasicMob(const std::string& name, int healValue, int expDrop, char rank) {
    BasicMob mob = basicMobRegistry[name];
    mob.setHealValue(healValue);
    mob.setExpDrop(expDrop);
    mob.setRank(rank);
    return mob;
}

BossMob MobFactory::createBossMob(const std::string& name, int healValue, int expDrop, char rank) {
    BossMob mob = bossMobRegistry[name];
    mob.setHealValue(healValue);
    mob.setExpDrop(expDrop);
    mob.setRank(rank);
    return mob;
}