#include "../header/chamber/chamber.hpp"
#include <algorithm>

// Operasi 4 sekawan
Chamber::Chamber(int id, const string& rank, double diffScaling, int minMobLevel, int maxMobLevel, const queue<Unit*>& allies, const queue<Unit*>& enemies)
    : id(id), rank(rank), diffScaling(diffScaling), minMobLevel(minMobLevel), maxMobLevel(maxMobLevel), allies(allies), enemies(enemies), battle(enemies, allies, PLAYER_TURN) {
        queue<Unit*> allies2 = allies;
        while (!allies2.empty()) {
            Character* ally = new Character(*dynamic_cast<Character*>(allies2.front()));
            initialAllies.push(ally);
            allies2.pop();
        }
        queue<Unit*> enemies2 = enemies;
        while (!enemies2.empty()) {
            Mob* enemy = new Mob(*dynamic_cast<Mob*>(enemies2.front()));
            initialAllies.push(enemy);
            enemies2.pop();
        }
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
    }
    cout << "Chamber assigned." << endl;
    return *this;
}
void Chamber::resetChamberBattle() {
    queue<Unit*> allies2 = initialAllies;
    while (!allies.empty()) {
        allies.pop();
    }
    while (!allies2.empty()) {
        Character* ally = new Character(*dynamic_cast<Character*>(allies2.front()));
        allies.push(ally);
        allies2.pop();
    }
    while (!enemies.empty()) {
        enemies.pop();
    }
    queue<Unit*> enemies2 = initialEnemies;
    while (!enemies2.empty()) {
        Mob* enemy = new Mob(*dynamic_cast<Mob*>(enemies2.front()));
        enemies.push(enemy);
        enemies2.pop();
    }
    cout << "Chamber battle reset." << endl;
}

// Getters and Setters
int Chamber::getId() const {
    return id;
}
void Chamber::setId(int id) {
    this->id = id;
    cout << "Chamber ID set." << endl;
}
string Chamber::getRank() const {
    return rank;
}
void Chamber::setRank(const string& rank) {
    this->rank = rank;
    cout << "Chamber rank set." << endl;
}
double Chamber::getDiffScaling() const {
    return diffScaling;
}
void Chamber::setDiffScaling(double diffScaling) {
    this->diffScaling = diffScaling;
    cout << "Chamber diff scaling set." << endl;
}
int Chamber::getMinMobLevel() const {
    return minMobLevel;
}
void Chamber::setMinMobLevel(int minMobLevel) {
    this->minMobLevel = minMobLevel;
    cout << "Chamber min mob level set." << endl;
}
int Chamber::getMaxMobLevel() const {
    return maxMobLevel;
}
void Chamber::setMaxMobLevel(int maxMobLevel) {
    this->maxMobLevel = maxMobLevel;
    cout << "Chamber max mob level set." << endl;
}
queue<Unit*> Chamber::getAllies() const {
    return allies;
}
void Chamber::setAllies(const queue<Unit*>& allies) {
    this->allies = allies;
    cout << "Chamber allies set." << endl;
}
queue<Unit*> Chamber::getEnemies() const {
    return enemies;
}
void Chamber::setEnemies(const queue<Unit*>& enemies) {
    this->enemies = enemies;
    cout << "Chamber enemies set." << endl;
}
void Chamber::addAlly(Unit* ally) {
    allies.push(ally);
    cout << "Chamber ally added." << endl;
}
void Chamber::addEnemy(Unit* enemy) {
    enemies.push(enemy);
    cout << "Chamber enemy added." << endl;
}
void Chamber::removeAlly(Unit* ally) {
    queue<Unit*> temp;
    while (!allies.empty()) {
        if (allies.front() != ally) {
            temp.push(allies.front());
        }
        allies.pop();
    }
    allies = temp;
    cout << "Chamber ally removed." << endl;
}
void Chamber::removeEnemy(Unit* enemy) {
    queue<Unit*> temp;
    while (!enemies.empty()) {
        if (enemies.front() != enemy) {
            temp.push(enemies.front());
        }
        enemies.pop();
    }
    enemies = temp;
    cout << "Chamber enemy removed." << endl;
}
bool Chamber::checkBattleStatus() {
    return battle.isBattleOver();
}
int Chamber::checkCurrentWinOrLose() {
    if (battle.isAlliesEmpty()) {
        return WIN_BATTLE;
    } else if (battle.isEnemiesEmpty()) {
        return LOSE_BATTLE;
    }
}
