#include "../header/battle/battle.hpp"

Battle::Battle(const queue<Unit*>& enemies, const queue<Unit*>& allies, int turn = PLAYER_TURN)
    : turn(turn), enemies(enemies), allies(allies) {
        enemyTurns = enemies;
        allyTurns = allies;
        cout << "Battle initialized." << endl;
    }

Battle::~Battle() {
    // Destructor implementation
}

Battle::Battle(const Battle& other)
    : turn(other.turn), enemies(other.enemies), allies(other.allies), enemyTurns(other.enemyTurns), allyTurns(other.allyTurns) {
        cout << "Battle copied." << endl;
    }

Battle& Battle::operator=(const Battle& other) {
    if (this != &other) {
        turn = other.turn;
        enemies = other.enemies;
        allies = other.allies;
        enemyTurns = other.enemyTurns;
        allyTurns = other.allyTurns;
    }
    cout << "Battle assigned." << endl;
    return *this;
}
int Battle::getTurn() const {
    return turn;
}
void Battle::setTurn(int turn) {
    this->turn = turn;
    cout << "Turn set" << endl;
}
queue<Unit*> Battle::getEnemies() const {
    return enemies;
}
void Battle::setEnemies(const queue<Unit*>& enemies) {
    this->enemies = enemies;
    cout << "Enemies set" << endl;
}
queue<Unit*> Battle::getAllies() const {
    return allies;
}
void Battle::setAllies(const queue<Unit*>& allies) {
    this->allies = allies;
    cout << "Allies set" << endl;
}
void Battle::setEnemyTurns(const queue<Unit*>& enemyTurns) {
    this->enemyTurns = enemyTurns;
    cout << "Enemy turns set." << endl;
}
void Battle::setAllyTurns(const queue<Unit*>& allyTurns) {
    this->allyTurns = allyTurns;
    cout << "Ally turns set." << endl;
}
queue<Unit*> Battle::getEnemyTurns() const {
    return enemyTurns;
}
queue<Unit*> Battle::getAllyTurns() const {
    return allyTurns;
}
void Battle::addEnemy(Unit* enemy) {
    enemies.push(enemy);
    cout << "Enemy added." << endl;
}
void Battle::addAlly(Unit* ally) {
    allies.push(ally);
    cout << "Ally added." << endl;
}
void Battle::removeCurrentEnemy() {
    enemies.pop();
    cout << "Current enemy removed." << endl;
}
void Battle::removeCurrentAlly() {
    allies.pop();
    cout << "Current ally removed." << endl;
}
void Battle::removeEnemy(Unit* enemy) {
    bool success = false;
    queue<Unit*> temp;
    while (!enemies.empty()) {
        if (enemies.front() != enemy) {
            temp.push(enemies.front());
        } else {
            success = true;
        }
        enemies.pop();
    }
    enemies = temp;

    queue<Unit*> temp2;
    while (!enemyTurns.empty()) {
        if (enemyTurns.front() != enemy) {
            temp2.push(enemyTurns.front());
        }
        enemyTurns.pop();
    }
    enemyTurns = temp2;
    if (success) {
        cout << "Enemy removed." << endl;
    } else {
        cout << "Enemy not found." << endl;
    }
}
void Battle::removeAlly(Unit* ally) {
    bool success = false;
    queue<Unit*> temp;
    while (!allies.empty()) {
        if (allies.front() != ally) {
            temp.push(allies.front());
        } else {
            success = true;
        }
        allies.pop();
    }
    allies = temp;

    queue<Unit*> temp2;
    while (!allyTurns.empty()) {
        if (allyTurns.front() != ally) {
            temp2.push(allyTurns.front());
        }
        allyTurns.pop();
    }
    allyTurns = temp2;
    if (success) {
        cout << "Ally removed." << endl;
    } else {
        cout << "Ally not found." << endl;
    }
}
int Battle::endBattle() {
    if (enemies.empty()) {
        cout << "Battle won." << endl;
        return WIN_BATTLE;
    } else if (allies.empty()) {
        cout << "Battle lost." << endl;
        return LOSE_BATTLE;
    }
}
void Battle::nextTurn() {
    if (turn == PLAYER_TURN) {
        if (allyTurns.empty()) {
            turn = ENEMY_TURN;
            allyTurns = allies;
        } else {
            allyTurns.pop();
        }
    }
    if (turn == ENEMY_TURN) {
        if (enemyTurns.empty()) {
            turn = PLAYER_TURN;
            enemyTurns = enemies;
        } else {
            enemyTurns.pop();
        }
    }
    cout << "Turn changed." << endl;
    if (turn == PLAYER_TURN) {
        cout << "Player's turn." << endl;
    } else {
        cout << "Enemy's turn." << endl;
    }
}
void Battle::currentTurnAttack(Unit* target) {
    bool success = false;
    if (turn == PLAYER_TURN) {
        queue<Unit*> enemies2 = enemies;
        while (!enemies2.empty() && enemies2.front() != target) {
            enemies2.pop();
        }
        if (enemies2.empty()) {
            cout << "Target not found." << endl;
            return;
        } else {
            allyTurns.front()->attack(enemies2.front());
            if (enemies2.front()->getCurrentHealth() <= 0) {
                removeEnemy(enemies2.front());
                success = true;
            }
        }
    } else {
        queue<Unit*> allies2 = allies;
        while (!allies2.empty() && allies2.front() != target) {
            allies2.pop();
        }
        if (allies2.empty()) {
            cout << "Target not found." << endl;
            return;
        } else {
            enemyTurns.front()->attack(allies2.front());
            if (allies2.front()->getCurrentHealth() <= 0) {
                removeAlly(allies2.front());
                success = true;
            }
        }
    }
    cout << "Current turn attack executed." << endl;
}
void Battle::currentTurnUsePotion(Potion* potion) {
    if (turn == PLAYER_TURN) {
        allyTurns.front()->usePotion(potion);
    } else {
        // Ya gabisalah bodoh
    }
    cout << "Current turn use potion executed." << endl;
}
bool Battle::isBattleOver() const {
    return enemies.empty() || allies.empty();
}
void Battle::currentTurnAddEffect(const Effect* effect) {
    if (turn == PLAYER_TURN) {
        allyTurns.front()->addEffect(effect);
    } else {
        enemyTurns.front()->addEffect(effect);
    }
    cout << "Current turn add effect executed." << endl;
}
void Battle::currentTurnRemoveEffect(const Effect* effect) {
    if (turn == PLAYER_TURN) {
        allyTurns.front()->removeEffect(effect);
    } else {
        enemyTurns.front()->removeEffect(effect);
    }
    cout << "Current turn remove effect executed." << endl;
}
void Battle::currentTurnUseSkillTo(Unit* target, const Skill* skill) {
    if (turn == PLAYER_TURN) {
        if (dynamic_cast<Mob*>(target)) {
            queue<Unit*> enemies2 = enemies;
            while (!enemies2.empty() && enemies2.front() != target) {
                enemies2.pop();
            }
            if (enemies2.empty()) {
                cout << "Target not found." << endl;
                return;
            } else {
                allyTurns.front()->useSkill(enemies2.front(), skill);
                if (enemies2.front()->getCurrentHealth() <= 0) {
                    removeEnemy(enemies2.front());
                }
            }
        } else if (dynamic_cast<Character*>(target)) {
            queue<Unit*> allies2 = allies;
            while (!allies2.empty() && allies2.front() != target) {
                allies2.pop();
            }
            if (allies2.empty()) {
                cout << "Target not found." << endl;
                return;
            } else {
                enemyTurns.front()->useSkill(allies2.front(), skill);
                if (allies2.front()->getCurrentHealth() <= 0) {
                    removeAlly(allies2.front());
                }
            }
        }
    } else {
        if (dynamic_cast<Mob*>(target)) {
            queue<Unit*> allies2 = allies;
            while (!allies2.empty() && allies2.front() != target) {
                allies2.pop();
            }
            if (allies2.empty()) {
                cout << "Target not found." << endl;
                return;
            } else {
                enemyTurns.front()->useSkill(allies2.front(), skill);
                if (allies2.front()->getCurrentHealth() <= 0) {
                    removeAlly(allies2.front());
                }
            }
        } else if (dynamic_cast<Character*>(target)) {
            queue<Unit*> enemies2 = enemies;
            while (!enemies2.empty() && enemies2.front() != target) {
                enemies2.pop();
            }
            if (enemies2.empty()) {
                cout << "Target not found." << endl;
                return;
            } else {
                allyTurns.front()->useSkill(enemies2.front(), skill);
                if (enemies2.front()->getCurrentHealth() <= 0) {
                    removeEnemy(enemies2.front());
                }
            }
        }
    }
    cout << "Current turn use skill executed." << endl;
}
void Battle::addEffectToUnit(Unit* unit, const Effect* effect) {
    bool success = false;
    if (dynamic_cast<Mob*>(unit)) {
        queue<Unit*> temp;
        while (!enemies.empty()) {
            if (enemies.front() != unit) {
                temp.push(enemies.front());
            } else {
                enemies.front()->addEffect(effect);
                if (enemies.front()->getCurrentHealth() > 0) {
                    temp.push(enemies.front());
                } else {
                    queue<Unit*> temp2;
                    while (!enemyTurns.empty()) {
                        if (enemyTurns.front() != unit) {
                            temp2.push(enemyTurns.front());
                        }
                        enemyTurns.pop();
                    }
                    enemyTurns = temp2;
                }
                success = true;
            }
            enemies.pop();
        }
        enemies = temp;
    } else if (dynamic_cast<Character*>(unit)) {
        queue<Unit*> temp;
        while (!allies.empty()) {
            if (allies.front() != unit) {
                temp.push(allies.front());
            } else {
                allies.front()->addEffect(effect);
                if (allies.front()->getCurrentHealth() > 0) {
                    temp.push(allies.front());
                } else {
                    queue<Unit*> temp2;
                    while (!allyTurns.empty()) {
                        if (allyTurns.front() != unit) {
                            temp2.push(allyTurns.front());
                        }
                        allyTurns.pop();
                    }
                    allyTurns = temp2;
                }
                success = true;
            }
            allies.pop();
        }
        allies = temp;
    }
    if (success) {
        cout << "Effect added to unit." << endl;
    } else {
        cout << "Unit not found." << endl;
    }
}
void Battle::removeEffectFromUnit(Unit* unit, const Effect* effect) {
    bool success = false;
    if (dynamic_cast<Mob*>(unit)) {
        queue<Unit*> temp;
        while (!enemies.empty()) {
            if (enemies.front() != unit) {
                temp.push(enemies.front());
            } else {
                enemies.front()->removeEffect(effect);
                temp.push(enemies.front());
                success = true;
            }
            enemies.pop();
        }
        enemies = temp;
    } else if (dynamic_cast<Character*>(unit)) {
        queue<Unit*> temp;
        while (!allies.empty()) {
            if (allies.front() != unit) {
                temp.push(allies.front());
            } else {
                allies.front()->removeEffect(effect);
                temp.push(allies.front());
                success = true;
            }
            allies.pop();
        }
        allies = temp;
    }
    if (success) {
        cout << "Effect removed from unit." << endl;
    } else {
        cout << "Unit not found." << endl;
    }
}
bool Battle::isAlliesEmpty() const {
    return allies.empty();
}
bool Battle::isEnemiesEmpty() const {
    return enemies.empty();
}
void Battle::advanceEnemyInQueue(Unit* mob, int steps) {
    bool success = false;
    queue<Unit*> temp;
    queue<Unit*> temp2;
    int count = 0;
    while (!enemies.empty()) {
        if (enemies.front() == mob) {
            success = true;
            break;
        } else {
            temp.push(enemies.front());
            enemies.pop();
            count++;
        }
    }
    int len = temp.size();
    for (int i = 0; i < count-len; ++i) {
        if (!enemies.empty()) {
            temp2.push(temp.front());
            temp.pop();
        }
    }
    temp2.push(enemies.front());
    temp.pop();
    while (!temp.empty()) {
        temp2.push(temp.front());
        temp.pop();
    }
    while (!enemies.empty()) {
        temp2.push(enemies.front());
        enemies.pop();
    }
    enemies = temp2;
    if (success) {
        cout << "Enemy advanced in queue." << endl;
    } else {
        cout << "Enemy not found." << endl;
    }
}