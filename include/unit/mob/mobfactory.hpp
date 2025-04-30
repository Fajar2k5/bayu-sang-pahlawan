#include <iostream>
#include <map>
#include <vector>
#include <string>
#include "../unit.hpp"
#include "mob.hpp"
#include "basicmob.hpp"
#include "bossmob.hpp"

#ifndef MOBFACTORY_H
#define MOBFACTORY_H

class MobFactory
{
private:
    map<string, BasicMob> basicMobRegistry;
    map<string, BossMob> bossMobRegistry;
public:
    MobFactory(/* args */);
    ~MobFactory();
    vector<string> getAllBasicMobNames() const;
    vector<string> getAllBossMobNames() const;
    // void registerMob(Mob& mob);
    // Mob createMob(string mobType, int healValue, int expDrop, char rank);
    void registerBasicMob(const string& name, BasicMob mob);
    void registerBossMob(const string& name, BossMob mob);
    BasicMob createBasicMob(const std::string& name, int healValue, int expDrop, char rank);
    BossMob createBossMob(const std::string& name, int healValue, int expDrop, char rank);
};

#endif