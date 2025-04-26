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

class MobFactory : public BasicMob, BossMob
{
private:
    map<string, BasicMob> basicMobRegistry;
    map<string, BossMob> bossMobRegistry;
public:
    MobFactory(/* args */);
    ~MobFactory();
    MobFactory(const MobFactory& other);
    vector<string> getAllBasicMob();
    vector<string> getAllBossMob();
    void registerMob(Mob& mob);
    Mob createMob(string mobType, int healValue, int expDrop, char rank);
};

#endif