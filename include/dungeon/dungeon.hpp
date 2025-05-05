#ifndef _H_DUNGEON_HPP_
#define _H_DUNGEON_HPP_

#include <string>
#include <iostream>
#include <cstdlib>
using namespace std;
#include <queue>
#include "../chamber/chamber.hpp"
#include "dungeon_exceptions.hpp"
#include "../unit/mob/mobfactory.hpp"
#include "../inventory/Inventory.hpp"

#define E_CHAMBER_COUNT 1
#define D_CHAMBER_COUNT 2
#define C_CHAMBER_COUNT 3
#define B_CHAMBER_COUNT 4
#define A_CHAMBER_COUNT 5
#define S_CHAMBER_COUNT 6

#define E_MIN_LEVEL 0
#define D_MIN_LEVEL 10
#define C_MIN_LEVEL 20
#define B_MIN_LEVEL 25
#define A_MIN_LEVEL 35
#define S_MIN_LEVEL 50

#define E_SCALING 1
#define D_SCALING 1.5
#define C_SCALING 2
#define B_SCALING 3
#define A_SCALING 4
#define S_SCALING 5

#define E_ENTRY_COST 0
#define D_ENTRY_COST 0
#define C_ENTRY_COST 150
#define B_ENTRY_COST 300
#define A_ENTRY_COST 500
#define S_ENTRY_COST 1000

#define E_MIN_MOB_LEVEL 0
#define D_MIN_MOB_LEVEL 0
#define C_MIN_MOB_LEVEL 10
#define B_MIN_MOB_LEVEL 20
#define A_MIN_MOB_LEVEL 30
#define S_MIN_MOB_LEVEL 50

#define E_MAX_MOB_LEVEL 10
#define D_MAX_MOB_LEVEL 25
#define C_MAX_MOB_LEVEL 35
#define B_MAX_MOB_LEVEL 50
#define A_MAX_MOB_LEVEL 75
#define S_MAX_MOB_LEVEL 100


// ITULOH
#define E_EXP_REWARD 100
#define D_EXP_REWARD 100
#define C_EXP_REWARD 100
#define B_EXP_REWARD 100
#define A_EXP_REWARD 100
#define S_EXP_REWARD 100
#define SPECIAL_EXP_REWARD 100

#define E_GOLD_REWARD 100
#define D_GOLD_REWARD 100
#define C_GOLD_REWARD 100
#define B_GOLD_REWARD 100
#define A_GOLD_REWARD 100
#define S_GOLD_REWARD 100
#define SPECIAL_GOLD_REWARD 100

#define E_GOLD_PENALTY 100
#define D_GOLD_PENALTY 100
#define C_GOLD_PENALTY 100
#define B_GOLD_PENALTY 100
#define A_GOLD_PENALTY 100
#define S_GOLD_PENALTY 100
#define SPECIAL_GOLD_PENALTY 100

#define E_EXP_PENALTY 100
#define D_EXP_PENALTY 100
#define C_EXP_PENALTY 100
#define B_EXP_PENALTY 100
#define A_EXP_PENALTY 100
#define S_EXP_PENALTY 100
#define SPECIAL_EXP_PENALTY 100

class Dungeon {
    private:
        string rank;
        double diffScaling;
        queue<Chamber*> chambers;
        int minPlayerLevel;
        int minMobLevel;
        int maxMobLevel;
        int entryCost;
        int chamberCount;
        bool doubleDungeon;
        int goldReward;
        int expReward;
        int goldPenalty;
        int expPenalty;
        vector<Item*> newItems;
        int newItemCount;
        queue<Unit*> allies;
        vector<Inventory*> initialInventory;

        // Probably not needed, just in case to keep track of stats before entering dungeon
        // Stats initialStats;
        // probably not needed, just in case to keep track of which chamber
        int chamberIdCounter;
        int chamberLeft;
    public:
        // Constructor
        Dungeon(const string& rank, int goldReward, int expReward,
                int goldPenalty, int expPenalty, queue<Unit*> allies);
        // Destructor
        ~Dungeon();
        // Copy Constructor
        Dungeon(const Dungeon& other);
        // Assignment Operator
        Dungeon& operator=(const Dungeon& other);

        // Getters and Setters
        string getRank() const;
        void setRank(const string& rank);
        double getDiffScaling() const;
        void setDiffScaling(double diffScaling);
        int getMinPlayerLevel() const;
        void setMinPlayerLevel(int minPlayerLevel);
        int getMinMobLevel() const;
        void setMinMobLevel(int minMobLevel);
        int getMaxMobLevel() const;
        void setMaxMobLevel(int maxMobLevel);
        int getEntryCost() const;
        void setEntryCost(int entryCost);
        int getChamberCount() const;
        void setChamberCount(int chamberCount);
        bool isDoubleDungeon() const;
        void setDoubleDungeon(bool doubleDungeon);
        int getGoldReward() const;
        void setGoldReward(int goldReward);
        int getExpReward() const;
        void setExpReward(int expReward);
        int getGoldPenalty() const;
        void setGoldPenalty(int goldPenalty);
        int getExpPenalty() const;
        void setExpPenalty(int expPenalty);
        queue<Chamber*> getChambers() const;
        void setChambers(const queue<Chamber*>& chambers);
        void addChamber(Chamber* chamber);
        bool checkDungeonFinished();
        vector<Item*> getNewItems();
        void nextChamber();
        void addNewItem(Item* item);
        bool checkLose();
        Chamber* getCurrentChamber();
        void resetDungeonChambers();
        int getChamberLeft();
        void setChamberLeft(int chamberLeft);
        void resetInventory();
        void addNewItemCount();
};

#endif