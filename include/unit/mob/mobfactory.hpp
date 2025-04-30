#include <iostream>
#include <map>
#include <vector>
#include <string>
#include "../unit.hpp"
#include "mob.hpp"
#include "basicmob.hpp"
#include "bossmob.hpp"
#include "../../config/FileReader.hpp"
#include "../../skill/SkillRegistry.hpp"

#ifndef MOBFACTORY_H
#define MOBFACTORY_H

class MobFactory
{
private:
    static map<string, BasicMob> basicMobRegistry;
    static map<string, BossMob> bossMobRegistry;
public:
    static vector<string> getAllBasicMobNames();
    static vector<string> getAllBossMobNames();

    static void registerMobsFromFile(const string& filePath);
    static void registerMobLootsFromFile(const string& filePath);

    static void registerBasicMob(const string& id, BasicMob mob);
    static BasicMob createBasicMob(const std::string& id);
    static BasicMob createRandomBasicMob();
    static void registerBossMob(const string& id, BossMob mob);
    static BossMob createBossMob(const std::string& id);
    static BossMob createRandomBossMob();
};

#endif