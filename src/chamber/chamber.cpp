#include "../include/chamber/chamber.hpp"
#include <algorithm>

// Operasi 4 sekawan
Chamber::Chamber(int id, const string& rank, double diffScaling, int minMobLevel, int maxMobLevel, queue<Unit*>& allies, queue<Unit*>& enemies)
    : id(id), rank(rank), diffScaling(diffScaling), minMobLevel(minMobLevel), maxMobLevel(maxMobLevel)
{
    if (allies.empty()) throw ChamberLogicException("Allies list cannot be empty.");
    if (enemies.empty()) throw ChamberLogicException("Enemies list cannot be empty.");

    queue<Unit*> alliesCopy = allies;
    // while (!alliesCopy.empty()) {
    //     if (!alliesCopy.front()) throw ChamberNullPointerException("Null pointer found in allies.");
    //     Unit* cloned = alliesCopy.front()->clone();
    //     this->allies.push(cloned);
    //     initialAllies.push(cloned->clone());
    //     alliesCopy.pop();
    // }

    queue<Unit*> enemiesCopy = enemies;
    // while (!enemiesCopy.empty()) {
    //     if (!enemiesCopy.front()) throw ChamberNullPointerException("Null pointer found in enemies.");
    //     Unit* cloned = enemiesCopy.front()->clone();
    //     this->enemies.push(cloned);
    //     initialEnemies.push(cloned->clone());
    //     enemiesCopy.pop();
    // }

    battle = new Battle(enemiesCopy, alliesCopy, PLAYER_TURN);
    cout << "Chamber initialized." << endl;
}
    
Chamber::~Chamber() {
    // Destructor implementation
}

Chamber::Chamber(const Chamber& other)
    : id(other.id), rank(other.rank), diffScaling(other.diffScaling),
      minMobLevel(other.minMobLevel), maxMobLevel(other.maxMobLevel),
      allies(other.allies), enemies(other.enemies), battle(other.battle),
      initialAllies(other.initialAllies), initialEnemies(other.initialEnemies) {
    cout << "Chamber copied." << endl;
      }

Chamber& Chamber::operator=(const Chamber& other) {
    if (this != &other) {
        id = other.id;
        rank = other.rank;
        diffScaling = other.diffScaling;
        minMobLevel = other.minMobLevel;
        maxMobLevel = other.maxMobLevel;
        allies = other.allies;
        enemies = other.enemies;
        initialAllies = other.initialAllies;
        initialEnemies = other.initialEnemies;
        battle = other.battle;
    }
    cout << "Chamber assigned." << endl;
    return *this;
}
void Chamber::resetChamberBattle() {
    // while (!allies.empty()) {
    //     delete allies.front();
    //     allies.pop();
    // }
    
    queue<Unit*> tempAllies = initialAllies;
    // while (!tempAllies.empty()) {
    //     allies.push(tempAllies.front()->clone());
    //     tempAllies.pop();
    // }
    
    // while (!enemies.empty()) {
    //     delete enemies.front();
    //     enemies.pop();
    // }
    
    queue<Unit*> tempEnemies = initialEnemies;
    // while (!tempEnemies.empty()) {
    //     enemies.push(tempEnemies.front()->clone());
    //     tempEnemies.pop();
    // }
    battle = new Battle(tempEnemies, tempAllies, PLAYER_TURN);
    cout << "Chamber battle reset." << endl;
}


// Getters and Setters
int Chamber::getId() const {
    return id;
}
void Chamber::setId(int id) {
    if (id < 0) throw ChamberLogicException("Chamber ID cannot be negative.");
    this->id = id;
    cout << "Chamber ID set." << endl;
}
string Chamber::getRank() const {
    return rank;
}
void Chamber::setRank(const string& rank) {
    if (rank != "E" && rank != "D" && rank != "C" && rank != "B" && rank != "A" && rank != "S") {
        throw ChamberLogicException("Invalid chamber rank.");
    }
    this->rank = rank;
    cout << "Chamber rank set." << endl;
}
double Chamber::getDiffScaling() const {
    return diffScaling;
}
void Chamber::setDiffScaling(double diffScaling) {
    if (diffScaling < 0) throw ChamberLogicException("Chamber diff scaling cannot be negative.");
    this->diffScaling = diffScaling;
    cout << "Chamber diff scaling set." << endl;
}
int Chamber::getMinMobLevel() const {
    return minMobLevel;
}
void Chamber::setMinMobLevel(int minMobLevel) {
    if (minMobLevel < 0) throw ChamberLogicException("Chamber min mob level cannot be negative.");
    this->minMobLevel = minMobLevel;
    cout << "Chamber min mob level set." << endl;
}
int Chamber::getMaxMobLevel() const {
    return maxMobLevel;
}
void Chamber::setMaxMobLevel(int maxMobLevel) {
    if (maxMobLevel < 0) throw ChamberLogicException("Chamber max mob level cannot be negative.");
    this->maxMobLevel = maxMobLevel;
    cout << "Chamber max mob level set." << endl;
}
queue<Unit*> Chamber::getAllies() const {
    return battle->getAllies();
}
void Chamber::setAllies(const queue<Unit*>& allies) {
    if (allies.empty()) throw ChamberLogicException("Chamber allies cannot be empty.");
    this->allies = allies;
    cout << "Chamber allies set." << endl;
}
queue<Unit*> Chamber::getEnemies() const {
    return battle->getEnemies();
}
void Chamber::setEnemies(const queue<Unit*>& enemies) {
    if (enemies.empty()) throw ChamberLogicException("Chamber enemies cannot be empty.");
    this->enemies = enemies;
    cout << "Chamber enemies set." << endl;
}
void Chamber::addAlly(Unit* ally) {
    if (!ally) throw ChamberNullPointerException("Ally pointer is null.");
    allies.push(ally);
    cout << "Chamber ally added." << endl;
}
void Chamber::addEnemy(Unit* enemy) {
    if (!enemy) throw ChamberNullPointerException("Enemy pointer is null.");
    enemies.push(enemy);
    cout << "Chamber enemy added." << endl;
}
void Chamber::removeAlly(Unit* ally) {
    if (!ally) throw ChamberNullPointerException("Ally pointer is null.");
    bool found = false;
    queue<Unit*> temp;
    while (!allies.empty()) {
        if (allies.front() != ally) {
            temp.push(allies.front());
        } else {
            found = true;
        }
        allies.pop();
    }
    allies = temp;
    if (!found) throw ChamberLogicException("Ally not found.");
    cout << "Chamber ally removed." << endl;
}
void Chamber::removeEnemy(Unit* enemy) {
    if (!enemy) throw ChamberNullPointerException("Enemy pointer is null.");
    bool found = false;
    queue<Unit*> temp;
    while (!enemies.empty()) {
        if (enemies.front() != enemy) {
            temp.push(enemies.front());
        } else {
            found = true;
        }
        enemies.pop();
    }
    enemies = temp;
    if (!found) throw ChamberLogicException("Enemy not found.");
    cout << "Chamber enemy removed." << endl;
}
bool Chamber::checkBattleStatus() {
    return battle->isBattleOver();
}
int Chamber::checkCurrentWinOrLose() {
    if (battle->isAlliesEmpty()) {
        return LOSE_BATTLE;
    } else if (battle->isEnemiesEmpty()) {
        return WIN_BATTLE;
    } else {
        return BATTLE_RUN_AWAY;
    }
}
int Chamber::getCurrentTurn() {
    return battle->getTurn();
}
void Chamber::setCurrentTurn(int turn) {
    battle->setTurn(turn);
    cout << "Chamber current turn set." << endl;
}
Battle* Chamber::getBattle() {
    return battle;
}
void Chamber::setBattle(Battle* battle) {
    if (!battle) throw ChamberNullPointerException("Battle pointer is null.");
    this->battle = battle;
    cout << "Chamber battle set." << endl;
}
void Chamber::nextTurn() {
    battle->nextTurn();
    cout << "Chamber next turn." << endl;
}
Unit* Chamber::getCurrentActiveUnit() {
    return battle->getCurrentActiveUnit();
}
void Chamber::currentEnemyDecideMove(Unit* target) {
    battle->currentEnemyDecideMove(target);
    cout << "Chamber current enemy decided move." << endl;
}
void Chamber::removeDeadUnits() {
    battle->removeDeadUnits();
}