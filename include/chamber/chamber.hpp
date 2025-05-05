#ifndef _H_CHAMBER_HPP_
#define _H_CHAMBER_HPP_

#include <string>
using namespace std;
#include <queue>
#include "../battle/battle.hpp"
#include <iostream>
#include "chamber_exceptions.hpp"
#include <algorithm>

class Chamber {
    private:
        int id;
        string rank;
        double diffScaling;
        int minMobLevel;
        int maxMobLevel;
        queue<Unit*> allies;
        queue<Unit*> enemies;
        queue<Unit*> initialAllies;
        queue<Unit*> initialEnemies;
        Battle* battle;
    public:
        // Constructor
        Chamber(int id, const string& rank, double diffScaling, int minMobLevel, int maxMobLevel, queue<Unit*>& allies, queue<Unit*>& enemies);
        // Destructor
        ~Chamber();
        // Copy Constructor
        Chamber(const Chamber& other);
        // Assignment Operator
        Chamber& operator=(const Chamber& other);

        // Getters and Setters
        int getId() const;
        void setId(int id);
        string getRank() const;
        void setRank(const string& rank);
        double getDiffScaling() const;
        void setDiffScaling(double diffScaling);
        int getMinMobLevel() const;
        void setMinMobLevel(int minMobLevel);
        int getMaxMobLevel() const;
        void setMaxMobLevel(int maxMobLevel);
        queue<Unit*> getAllies() const;
        void setAllies(const queue<Unit*>& allies);
        queue<Unit*> getEnemies() const;
        void setEnemies(const queue<Unit*>& enemies);
        void addAlly(Unit* ally);
        void addEnemy(Unit* enemy);
        void removeAlly(Unit* ally);
        void removeEnemy(Unit* enemy);
        bool checkBattleStatus();
        int checkCurrentWinOrLose();
        void resetChamberBattle();
        int getCurrentTurn();
        void setCurrentTurn(int turn);
        Battle* getBattle();
        void setBattle(Battle* battle);
        void nextTurn();
        Unit* getCurrentActiveUnit();
        void currentEnemyDecideMove(Unit* target);
        void removeDeadUnits();
    };

#endif