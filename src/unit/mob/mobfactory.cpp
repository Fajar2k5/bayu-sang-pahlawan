#include "../../../include/unit/mob/mobfactory.hpp"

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

void MobFactory::registerBasicMob(const std::string& id, BasicMob mob) {
    basicMobRegistry.at(id) = mob;
}

BasicMob MobFactory::createBasicMob(const std::string& id) {
    BasicMob mob = basicMobRegistry.at(id);
    return mob;
}

BasicMob MobFactory::createRandomMob() {
    srand(time(0));
    int randomIdx = rand() % basicMobRegistry.size();
    return basicMobRegistry.at(getAllBasicMobNames().at(randomIdx));
}

void MobFactory::registerBossMob(const std::string& id, BossMob mob) {
    bossMobRegistry.at(id) = mob;
}

BossMob MobFactory::createBossMob(const std::string& id) {
    BossMob mob = bossMobRegistry.at(id);
    return mob;
}

BossMob MobFactory::createRandomBossMob() {
    srand(time(0));
    int randomIdx = rand() % bossMobRegistry.size();
    return bossMobRegistry.at(getAllBossMobNames().at(randomIdx));
}