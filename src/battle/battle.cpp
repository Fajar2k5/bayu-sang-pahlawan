#include "../include/battle/battle.hpp"
#include "../include/battle/battle_exceptions.hpp"

Battle::Battle(queue<Unit*>& enemies, queue<Unit*>& allies, int turn = PLAYER_TURN)
    : turn(turn), enemies(enemies), allies(allies) {
        enemyTurns = queue<Unit*>(enemies);
        queue<Unit*>allyTurnsTemp = queue<Unit*>(allies);
        while (!allyTurnsTemp.empty() && dynamic_cast<Character*>(allyTurnsTemp.front()) != nullptr) {
            allyTurns.push(allyTurnsTemp.front());
            allyTurnsTemp.pop();
        }
        
        // if (allies.empty()) {
        //     throw BattleLogicException("Battle must have at least one ally.");
        // }
        // if (enemies.empty()) {
        //     throw BattleLogicException("Battle must have at least one enemy.");
        // }
        // queue<Unit*> temp;
        // queue<Unit*> temp2;
    
        // while (!allies.empty()) {
        //     if (!allies.front()) throw BattleNullPointerException("Ally pointer is null.");
        //     if (allies.front()->getCurrentHealth() <= 0) {
        //         throw BattleLogicException("Ally unit is already dead (health <= 0).");
        //     }
        //     temp.push(allies.front());
        //     allyTurns.push(allies.front());
        //     allies.pop();
        // }
        // allies = temp;
    
        // while (!enemies.empty()) {
        //     if (!enemies.front()) throw BattleNullPointerException("Enemy pointer is null.");
        //     if (enemies.front()->getCurrentHealth() <= 0) {
        //         throw BattleLogicException("Enemy unit is already dead (health <= 0).");
        //     }
        //     temp2.push(enemies.front());
        //     enemyTurns.push(enemies.front());
        //     enemies.pop();
        // }
        // enemies = temp2;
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
        queue<Unit*> temp = other.enemies;
        enemies = temp;
        queue<Unit*> temp2 = other.allies;
        allies = temp2;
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
    if (turn != PLAYER_TURN && turn != ENEMY_TURN) {
        throw BattleLogicException("Invalid turn value. Must be PLAYER_TURN (0) or ENEMY_TURN (1).");
    }
    this->turn = turn;
    cout << "Turn set" << endl;
}
queue<Unit*> Battle::getEnemies() const {
    return enemies;
}
void Battle::setEnemies(const queue<Unit*>& enemies) {
    if (enemies.empty()) {
        throw BattleLogicException("Battle must have at least one enemy.");
    }
    this->enemies = enemies;
    cout << "Enemies set" << endl;
}
queue<Unit*> Battle::getAllies() const {
    return allies;
}
void Battle::setAllies(const queue<Unit*>& allies) {
    if (allies.empty()) {
        throw BattleLogicException("Battle must have at least one ally.");
    }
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
    if (!enemy) throw BattleNullPointerException("Enemy pointer is null.");
    enemies.push(enemy);
    cout << "Enemy added." << endl;
}
void Battle::addAlly(Unit* ally) {
    if (!ally) throw BattleNullPointerException("Ally pointer is null.");
    allies.push(ally);
    cout << "Ally added." << endl;
}
void Battle::removeCurrentEnemy() {
    if (enemies.empty()) throw BattleLogicException("No enemies to remove.");
    enemies.pop();
    cout << "Current enemy removed." << endl;
}
void Battle::removeCurrentAlly() {
    if (allies.empty()) throw BattleLogicException("No allies to remove.");
    allies.pop();
    cout << "Current ally removed." << endl;
}
void Battle::removeEnemy(Unit* enemy) {
    if (!enemy) throw BattleNullPointerException("Enemy pointer is null.");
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
        throw BattleLogicException("Enemy not found.");
    }
}
void Battle::removeAlly(Unit* ally) {
    int size = allies.size();
    if (!ally) throw BattleNullPointerException("Ally pointer is null.");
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
    if (size == allies.size()) {
        cout << "Ally not found." << endl;
        throw BattleLogicException("Ally not removed.");
    }
    if (success) {
        cout << "Ally removed." << endl;
    } else {
        cout << "Ally not found." << endl;
        throw BattleLogicException("Ally not found.");
    }
}
int Battle::endBattle() {
    if (enemies.empty()) {
        cout << "Battle won." << endl;
        return WIN_BATTLE;
    } else if (allies.empty()) {
        cout << "Battle lost." << endl;
        return LOSE_BATTLE;
    } else {
        cout << "Run away from battle." << endl;
        return BATTLE_RUN_AWAY;
    }
}
void Battle::nextTurn() {
    // if (enemies.empty()) throw BattleLogicException("No enemies to attack");
    // if (allies.empty()) throw BattleLogicException("No allies");
    if (turn == PLAYER_TURN) {
        if (!allyTurns.empty()) {
            allyTurns.pop();
        }
        while (!allyTurns.empty() && allyTurns.front()->getCurrentHealth() <= 0) {
            allyTurns.pop();
        }
        if (allyTurns.empty()) {
            turn = ENEMY_TURN;
            queue<Unit*>allyTurnsTemp = queue<Unit*>(allies);
            while (!allyTurnsTemp.empty() && dynamic_cast<Character*>(allyTurnsTemp.front()) != nullptr && allyTurnsTemp.front()->getCurrentHealth() > 0) {
                allyTurns.push(allyTurnsTemp.front());
                allyTurnsTemp.pop();
            }
        }
    }
    else if (turn == ENEMY_TURN) {
        if (!enemyTurns.empty()) {
            enemyTurns.pop();
        }
        while (!enemyTurns.empty() && enemyTurns.front()->getCurrentHealth() <= 0) {
            enemyTurns.pop();
        }
        if (enemyTurns.empty()) {
            turn = PLAYER_TURN;
            enemyTurns = enemies;
        }
    }
    cout << "Turn changed." << endl;
    if (turn == PLAYER_TURN) {
        cout << "Player's turn." << endl;
    } else {
        cout << "Enemy's turn." << endl;
    }
    // if (enemies.empty()) throw BattleLogicException("No enemies to attack");
    // if (allies.empty()) throw BattleLogicException("No allies to attack");
    // if (allyTurns.empty()) throw BattleTurnException("No ally ready to attack");
    // if (enemyTurns.empty()) throw BattleTurnException("No enemy ready to attack");
}
void Battle::currentTurnAttack(Unit* target) {
    if (!target) throw BattleNullPointerException("Target pointer is null.");
    if (target->getCurrentHealth() <= 0) throw BattleLogicException("Target is already dead (health <= 0).");
    bool success = false;
    if (turn == PLAYER_TURN) {
        if (allyTurns.empty()) throw BattleTurnException("No ally ready to attack");
        if (enemies.empty()) throw BattleLogicException("No enemies to attack");
        bool found = false;
        queue<Unit*> temp = enemies;
        while (!temp.empty()) {
            if (temp.front() == target) {
                found = true;
                break;
            }
            temp.pop();
        }
        if (!found) throw BattleInvalidTargetException("Target not found in enemy queue");

        allyTurns.front()->attack(*target);
        if (target->getCurrentHealth() <= 0) {
            Mob* mob = dynamic_cast<Mob*>(target);
            Character* chara = dynamic_cast<Character*>(allyTurns.front());
            chara->addExp(mob->getExpDrop());
            BattleLogs::addLog(mob->getName() + " dropped " + std::to_string(mob->getExpDrop()) + " exp");
            mob->dropLoot(chara->getInventory());
            removeEnemy(target);
        }
    } else {
        if (enemyTurns.empty()) throw BattleTurnException("No enemy ready to attack");
        if (allies.empty()) throw BattleLogicException("No allies to attack");

        bool found = false;
        std::queue<Unit*> temp = allies;
        while (!temp.empty()) {
            if (temp.front() == target) {
                found = true;
                break;
            }
            temp.pop();
        }
        if (!found) throw BattleInvalidTargetException("Target not found in ally queue");

        enemyTurns.front()->attack(*target);
        if (target->getCurrentHealth() <= 0) {
            removeAlly(target);        // if (target->getCurrentHealth() <= 0) {
            // removeEnemy(target);
        }
        // }
    }
    if (!allyTurns.empty() && dynamic_cast<Necromancer*>(allyTurns.front())) {
        if (necroSummons.empty() || necroSummons.size() != dynamic_cast<Necromancer*>(allyTurns.front())->getSummons().size()) {
            necroSummons = dynamic_cast<Necromancer*>(allyTurns.front())->getSummons();
        } else {
            necroSummons.clear();
            for (auto summon : dynamic_cast<Necromancer*>(allyTurns.front())->getSummons()) {
                if (summon->getCurrentHealth() > 0) {
                    necroSummons.push_back(summon);
                }
            }
        }
    }
    for (auto summon : necroSummons) {
        if (summon->getCurrentHealth() > 0) {
            allies.push(summon);
        }
    }
    
    cout << "Current turn attack executed." << endl;
}
void Battle::currentTurnUsePotion(Potion* potion) {
    if (!potion) throw BattleNullPointerException("Potion pointer is null.");
    if (turn == PLAYER_TURN) {
        if (allyTurns.empty()) throw BattleTurnException("No ally ready to use potion");
        
        // Downcast from Unit* to Character* since only Character has usePotion()
        Character* character = dynamic_cast<Character*>(allyTurns.front());
        if (!character) {
            throw BattleLogicException("Current unit is not a Character and cannot use potions");
        }
        
        character->usePotion(potion);
    } else {
        throw BattleLogicException("Enemy cannot use potion");
    }
    cout << "Current turn use potion executed." << endl;
}
bool Battle::isBattleOver() const {
    return enemies.empty() || allies.empty() || enemyTurns.empty() || allyTurns.empty();
}
void Battle::currentTurnAddEffect(Effect* effect) {
    if (!effect) throw BattleNullPointerException("Effect pointer is null.");
    if (turn == PLAYER_TURN) {
        if (allyTurns.empty()) throw BattleTurnException("No ally ready to add effect");
        allyTurns.front()->addEffect(effect);
    } else {
        if (enemyTurns.empty()) throw BattleTurnException("No enemy ready to add effect");
        enemyTurns.front()->addEffect(effect);
    }
    cout << "Current turn add effect executed." << endl;
}
void Battle::currentTurnRemoveEffect(Effect* effect) {
    if (!effect) throw BattleNullPointerException("Effect pointer is null.");
    if (turn == PLAYER_TURN) {
        if (allyTurns.empty()) throw BattleTurnException("No ally ready to remove effect");
        allyTurns.front()->removeEffect(effect);
    } else {
        if (enemyTurns.empty()) throw BattleTurnException("No enemy ready to remove effect");
        enemyTurns.front()->removeEffect(effect);
    }
    cout << "Current turn remove effect executed." << endl;
}
void Battle::currentTurnUseSkillTo(Unit* target, Skill* skill) {
    if (!target) throw BattleNullPointerException("Target pointer is null.");
    if (!skill) throw BattleNullPointerException("Skill pointer is null.");
    if (turn == PLAYER_TURN) {
        if (allyTurns.empty()) throw BattleTurnException("No ally ready to use skill");
        if (dynamic_cast<Mob*>(target)) {
            if (allyTurns.empty()) throw BattleTurnException("No ally ready to attack");
            if (enemies.empty()) throw BattleLogicException("No enemies to attack");
            bool found = false;
            queue<Unit*> temp = enemies;
            while (!temp.empty()) {
                if (temp.front() == target) {
                    found = true;
                    break;
                }
                temp.pop();
            }
            if (!found) throw BattleInvalidTargetException("Target not found in enemy queue");

            allyTurns.front()->useSkill(skill, *target);
            if (target->getCurrentHealth() <= 0) {
                removeEnemy(target);
            }
        } else if (dynamic_cast<Character*>(target)) {
            if (allyTurns.empty()) throw BattleTurnException("No ally ready");
            if (allies.empty()) throw BattleLogicException("No allies to use skill to");
            bool found = false;
            queue<Unit*> temp = allies;
            while (!temp.empty()) {
                if (temp.front() == target) {
                    found = true;
                    break;
                }
                temp.pop();
            }
            if (!found) throw BattleInvalidTargetException("Target not found in allies queue");

            allyTurns.front()->useSkill(skill, *target);
            if (target->getCurrentHealth() <= 0) {
                removeAlly(target);
            }
        }
    } else {
        if (enemyTurns.empty()) throw BattleTurnException("No enemy ready to use skill");
        if (dynamic_cast<Mob*>(target)) {
            if (enemyTurns.empty()) throw BattleTurnException("No enemies ready");
            if (enemies.empty()) throw BattleLogicException("No enemies to use skill to");
            bool found = false;
            queue<Unit*> temp = enemies;
            while (!temp.empty()) {
                if (temp.front() == target) {
                    found = true;
                    break;
                }
                temp.pop();
            }
            if (!found) throw BattleInvalidTargetException("Target not found in enemy queue");

            enemyTurns.front()->useSkill(skill, *target);
            if (target->getCurrentHealth() <= 0) {
                removeEnemy(target);
            }
        } else if (dynamic_cast<Character*>(target)) {
            if (enemyTurns.empty()) throw BattleTurnException("No enemies ready");
            if (allies.empty()) throw BattleLogicException("No allies to use skill to");
            bool found = false;
            queue<Unit*> temp = allies;
            while (!temp.empty()) {
                if (temp.front() == target) {
                    found = true;
                    break;
                }
                temp.pop();
            }
            if (!found) throw BattleInvalidTargetException("Target not found in enemy queue");

            enemyTurns.front()->useSkill(skill, *target);
            if (target->getCurrentHealth() <= 0) {
                removeAlly(target);
            }
        }
    }
    cout << "Current turn use skill executed." << endl;
}
void Battle::addEffectToUnit(Unit* unit, Effect* effect) {
    if (!unit) throw BattleNullPointerException("Unit pointer is null.");
    if (!effect) throw BattleNullPointerException("Effect pointer is null.");
    bool success = false;
    if (dynamic_cast<Mob*>(unit)) {
        if (enemies.empty()) throw BattleLogicException("No enemies to add effect to");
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
        if (allies.empty()) throw BattleLogicException("No allies to add effect to");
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
        throw BattleLogicException("Unit not found.");
    }
}
void Battle::removeEffectFromUnit(Unit* unit, Effect* effect) {
    if (!unit) throw BattleNullPointerException("Unit pointer is null.");
    if (!effect) throw BattleNullPointerException("Effect pointer is null.");
    bool success = false;
    if (dynamic_cast<Mob*>(unit)) {
        if (enemies.empty()) throw BattleLogicException("No enemies to remove effect from");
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
        if (allies.empty()) throw BattleLogicException("No allies to remove effect from");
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
        throw BattleLogicException("Unit not found.");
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
        throw BattleLogicException("Enemy not found.");
    }
}
void Battle::sortEnemiesByAgility() {
    vector<Unit*> enemyVector;
    while (!enemies.empty()) {
        enemyVector.push_back(enemies.front());
        enemies.pop();
    }
    sort(enemyVector.begin(), enemyVector.end(), [](Unit* a, Unit* b) {
        return a->getStats().getAgility().calculateValue() > b->getStats().getAgility().calculateValue();
    });
    for (Unit* enemy : enemyVector) {
        enemies.push(enemy);
    }
}
Unit* Battle::getCurrentActiveUnit() {
    if (turn == PLAYER_TURN) {
        if (allyTurns.empty()) throw BattleTurnException("No ally ready to attack");
        return allyTurns.front();
    } else {
        if (enemyTurns.empty()) throw BattleTurnException("No enemy ready to attack");
        return enemyTurns.front();
    }
}
void Battle::currentEnemyDecideMove(Unit* target) {
    if (enemyTurns.empty()) throw BattleTurnException("No enemy ready to move");
    if (allies.empty()) throw BattleLogicException("No allies to attack");
    dynamic_cast<Mob*>(enemyTurns.front())->decideMove(*target);
    if (target->getCurrentHealth() <= 0) {
        removeAlly(target);
    }
}
void Battle::removeDeadUnits() {
    queue<Unit*> temp;
    while (!enemies.empty()) {
        if (enemies.front()->getCurrentHealth() > 0) {
            temp.push(enemies.front());
        } else {
            enemies.pop();
        }
    }
    enemies = temp;

    queue<Unit*> temp2;
    while (!allies.empty()) {
        if (allies.front()->getCurrentHealth() > 0) {
            temp2.push(allies.front());
        } else {
            allies.pop();
        }
    }
    allies = temp2;
}