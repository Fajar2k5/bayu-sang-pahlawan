#ifndef _H_BATTLE_HPP_
#define _H_BATTLE_HPP_

#include <queue>
#include <iostream>

#define PLAYER_TURN 0
#define ENEMY_TURN 1

#define LOSE_BATTLE 0
#define WIN_BATTLE 1

using namespace std;

class Skill {
    // Assume Skill class is already defined
};

class Effect {
    // Assume Effect class is already defined
};

class Unit {
    // Assume Unit class is already defined
    public:
        virtual ~Unit() {}
        void attack(Unit* unit);
        void addEffect(const Effect* effect);
        void removeEffect(const Effect* effect);
        void useSkill(Unit* target, const Skill* skill);
        void usePotion(Potion* potion);
        int getCurrentHealth() const;

};

class Mob: public Unit {
    public:
        ~Mob() {}
    // Assume Mob class is already defined
};

class Character: public Unit {
    // Assume Character class is already defined
    public:
        Character(const Character& other) : Unit(other) {}
        ~Character() {}
};

class Item {
    // Assume Item class is already defined
};

class Potion : public Item {
    // Assume Potion class is already defined
};

class Battle {
    private:
        int turn;
        queue<Unit*> enemies;
        queue<Unit*> allies;
        queue<Unit*> enemyTurns;
        queue<Unit*> allyTurns;
    public:
        // Constructor
        Battle(const queue<Unit*>& enemies, const queue<Unit*>& allies, int turn);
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
        void currentTurnAddEffect(const Effect* effect);
        void currentTurnRemoveEffect(const Effect* effect);
        void currentTurnUseSkillTo(Unit* target, const Skill* skill);
        void addEffectToUnit(Unit* unit, const Effect* effect);
        void removeEffectFromUnit(Unit* unit, const Effect* effect);
        void advanceEnemyInQueue(Unit* mob, int steps);
};

#endif