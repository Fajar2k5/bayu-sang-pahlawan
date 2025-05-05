#ifndef _H_BATTLE_HPP_
#define _H_BATTLE_HPP_

#include <queue>
#include <iostream>
#include <algorithm>
#include "../unit/unit.hpp"
#include "../unit/mob/mob.hpp"
#include "../unit/character/character.hpp"
#include "../skill/Skill.hpp"
#include "../effect/Effect.hpp"
#include "../items/Item.hpp"
#include "../items/Potion.hpp"
#include "../unit/character/necromancer.hpp"

#define PLAYER_TURN 0
#define ENEMY_TURN 1

#define LOSE_BATTLE 0
#define WIN_BATTLE 1
#define BATTLE_RUN_AWAY 2

using namespace std;

class Battle {
    private:
        int turn;
        queue<Unit*> enemies;
        queue<Unit*> allies;
        queue<Unit*> enemyTurns;
        queue<Unit*> allyTurns;
        vector<Mob*> necroSummons;
    public:
        // Constructor
        Battle(queue<Unit*>& enemies, queue<Unit*>& allies, int turn);
        // Destructor
        ~Battle();
        // Copy Constructor
        Battle(const Battle& other);
        // Assignment Operator
        Battle& operator=(const Battle& other);

        // Getters and Setters
        int getTurn() const;
        void setTurn(int turn);
        queue<Unit*> getEnemies() const;
        void setEnemies(const queue<Unit*>& enemies);
        queue<Unit*> getAllies() const;
        void setAllies(const queue<Unit*>& allies);
        void setEnemyTurns(const queue<Unit*>& enemyTurns);
        void setAllyTurns(const queue<Unit*>& allyTurns);
        queue<Unit*> getEnemyTurns() const;
        queue<Unit*> getAllyTurns() const;

        void addEnemy(Unit* enemy);
        void addAlly(Unit* ally);
        void removeCurrentEnemy();
        void removeCurrentAlly();
        void removeEnemy(Unit* enemy);
        void removeAlly(Unit* ally);

        bool isAlliesEmpty() const;
        bool isEnemiesEmpty() const;
        int endBattle();
        void nextTurn();
        void currentTurnAttack(Unit* target);
        void currentTurnUsePotion(Potion* potion);
        bool isBattleOver() const;
        void currentTurnAddEffect(Effect* effect);
        void currentTurnRemoveEffect(Effect* effect);
        void currentTurnUseSkillTo(Unit* target, Skill* skill);
        void addEffectToUnit(Unit* unit, Effect* effect);
        void removeEffectFromUnit(Unit* unit, Effect* effect);
        void advanceEnemyInQueue(Unit* mob, int steps);
        void sortEnemiesByAgility();
        Unit* getCurrentActiveUnit();
        void currentEnemyDecideMove(Unit* target);
        void removeDeadUnits();
};

#endif