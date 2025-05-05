#include "../include/dungeon/dungeon.hpp"

Dungeon::Dungeon(const string& rank, int goldReward, int expReward,
                 int goldPenalty, int expPenalty, queue<Unit*> allies)
    : rank(rank), goldReward(goldReward),
      expReward(expReward), goldPenalty(goldPenalty), expPenalty(expPenalty),
      chamberIdCounter(0) {
    if (rank == "E") {
        diffScaling = E_SCALING;
        minPlayerLevel = E_MIN_LEVEL;
        minMobLevel = E_MIN_MOB_LEVEL;
        maxMobLevel = E_MAX_MOB_LEVEL;
        entryCost = E_ENTRY_COST;
        chamberCount = E_CHAMBER_COUNT;
    } else if (rank == "D") {
        diffScaling = D_SCALING;
        minPlayerLevel = D_MIN_LEVEL;
        minMobLevel = D_MIN_MOB_LEVEL;
        maxMobLevel = D_MAX_MOB_LEVEL;
        entryCost = D_ENTRY_COST;
        chamberCount = D_CHAMBER_COUNT;
    } else if (rank == "C") {
        diffScaling = C_SCALING;
        minPlayerLevel = C_MIN_LEVEL;
        minMobLevel = C_MIN_MOB_LEVEL;
        maxMobLevel = C_MAX_MOB_LEVEL;
        entryCost = C_ENTRY_COST;
        chamberCount = C_CHAMBER_COUNT;
    } else if (rank == "B") {
        diffScaling = B_SCALING;
        minPlayerLevel = B_MIN_LEVEL;
        minMobLevel = B_MIN_MOB_LEVEL;
        maxMobLevel = B_MAX_MOB_LEVEL;
        entryCost = B_ENTRY_COST;
        chamberCount = B_CHAMBER_COUNT;
    } else if (rank == "A") {
        diffScaling = A_SCALING;
        minPlayerLevel = A_MIN_LEVEL;
        minMobLevel = A_MIN_MOB_LEVEL;
        maxMobLevel = A_MAX_MOB_LEVEL;
        entryCost = A_ENTRY_COST;
        chamberCount = A_CHAMBER_COUNT;
    } else if (rank == "S") {
        diffScaling = S_SCALING;
        minPlayerLevel = S_MIN_LEVEL;
        minMobLevel = S_MIN_MOB_LEVEL;
        maxMobLevel = S_MAX_MOB_LEVEL;
        entryCost = S_ENTRY_COST;
        chamberCount = S_CHAMBER_COUNT;
    } else if (rank == "Special") {
        diffScaling = 1;
        minPlayerLevel = 0;
        minMobLevel = 0;
        maxMobLevel = 100;
        entryCost = 0;
        chamberCount = 100;
    } else {
        throw DungeonLogicException("Invalid rank: " + rank);
    }
    this->chamberLeft = chamberCount;
    this->allies = allies;
    newItemCount = 0;
    queue<Unit*> alliesCopy = queue<Unit*>(allies);
    while (!alliesCopy.empty()) {
        Inventory* allyInventory = new Inventory(dynamic_cast<Character*>(alliesCopy.front())->getInventory());
        this->initialInventory.push_back(allyInventory);
        alliesCopy.pop();
    }
    // srand(time(0));
    this->doubleDungeon = (rand() % 2 == 0);
    int N = 5 * (this->doubleDungeon ? 2 : 1);
    int levelUp;
    queue<Unit*> enemies;
    for (int i = 0; i < chamberCount; ++i) {
        enemies = queue<Unit*>();
        cout << "Creating chamber " << i << "..." << endl;
        for (int j = 0; j < (((i < 4) && (this->rank == "Special")) ? (i+1) : N); ++j) {
            if (rank == "Special") {
                levelUp = i;
            } else {
                levelUp = (rand() % (maxMobLevel-minMobLevel-1)) + minMobLevel;
            }
            if (i == chamberCount-1 && j == N-1 && rank != "E" && rank != "D") {
                cout << "Creating boss..." << endl;
                // srand(time(0));
                Mob* boss = new BossMob(MobFactory::createRandomBossMob());
                boss->levelUp(levelUp);
                boss->getStats().getStrength().addMultiplier("Dungeon", diffScaling);
                boss->getStats().getAgility().addMultiplier("Dungeon", diffScaling);
                boss->getStats().getIntelligence().addMultiplier("Dungeon", diffScaling);
                enemies.push(boss);
                cout << "Boss created." << endl;
            }
            cout << "Creating mob..." << endl;
            Mob* mob = new BasicMob(MobFactory::createRandomBasicMob());
            mob->levelUp(levelUp);
            mob->getStats().getStrength().addMultiplier("Dungeon", diffScaling);
            mob->getStats().getAgility().addMultiplier("Dungeon", diffScaling);
            mob->getStats().getIntelligence().addMultiplier("Dungeon", diffScaling);
            enemies.push(mob);
            cout << "Mob created." << endl;
        }
        Chamber* chamber = new Chamber(i, rank, diffScaling, minMobLevel, maxMobLevel, allies, enemies);
        chambers.push(chamber);
        cout << "Chamber " << i << " created." << endl;
    }
    cout << "Dungeon created." << endl;
}

Dungeon::~Dungeon() {
    // Destructor implementation
}

Dungeon::Dungeon(const Dungeon& other)
    : rank(other.rank), diffScaling(other.diffScaling),
      minPlayerLevel(other.minPlayerLevel), minMobLevel(other.minMobLevel),
      maxMobLevel(other.maxMobLevel), entryCost(other.entryCost),
      chamberCount(other.chamberCount), doubleDungeon(other.doubleDungeon),
      goldReward(other.goldReward), expReward(other.expReward),
      goldPenalty(other.goldPenalty), expPenalty(other.expPenalty),
      chambers(other.chambers), chamberIdCounter(other.chamberIdCounter), newItems(other.newItems), allies(other.allies) {}

Dungeon& Dungeon::operator=(const Dungeon& other) {
    if (this != &other) {
        rank = other.rank;
        diffScaling = other.diffScaling;
        minPlayerLevel = other.minPlayerLevel;
        minMobLevel = other.minMobLevel;
        maxMobLevel = other.maxMobLevel;
        entryCost = other.entryCost;
        chamberCount = other.chamberCount;
        doubleDungeon = other.doubleDungeon;
        goldReward = other.goldReward;
        expReward = other.expReward;
        goldPenalty = other.goldPenalty;
        expPenalty = other.expPenalty;
        newItems = other.newItems;
        chambers = other.chambers;
        chamberIdCounter = other.chamberIdCounter;
        allies = other.allies;
    }
    cout << "Dungeon assigned." << endl;
    return *this;
}

void Dungeon::resetDungeonChambers() {
    // srand(time(0));
    this->chamberLeft = chamberCount;
    doubleDungeon = (rand() % 2 == 0);
    int N = 5 * (doubleDungeon ? 2 : 1);
    int levelUp;
    queue<Unit*> enemies;
    for (int i = 0; i < chamberCount; ++i) {
        for (int j = 0; j < (((i < 4) && (this->rank == "Special")) ? (i+1) : N); ++j) {
            if (rank == "Special") {
                levelUp = i;
            } else {
                levelUp = (rand() % (maxMobLevel-minMobLevel-1)) + minMobLevel;
            }
            if (i == chamberCount-1 && j == N-1 && rank != "E" && rank != "D") {
                // srand(time(0));
                Mob* boss = new BossMob(MobFactory::createRandomBossMob());
                boss->levelUp(levelUp);
                boss->getStats().getStrength().addMultiplier("Dungeon", diffScaling);
                boss->getStats().getAgility().addMultiplier("Dungeon", diffScaling);
                boss->getStats().getIntelligence().addMultiplier("Dungeon", diffScaling);
                enemies.push(boss);
            }
            Mob* mob = new BasicMob(MobFactory::createRandomBasicMob());
            mob->levelUp(levelUp);
            mob->getStats().getStrength().addMultiplier("Dungeon", diffScaling);
            mob->getStats().getAgility().addMultiplier("Dungeon", diffScaling);
            mob->getStats().getIntelligence().addMultiplier("Dungeon", diffScaling);
            enemies.push(mob);
        }
        Chamber *chamber = new Chamber(i, rank, diffScaling, minMobLevel, maxMobLevel, allies, enemies);
        chambers.push(chamber);
    }
    cout << "Dungeon created." << endl;
    cout << "Dungeon chambers reset." << endl;
}

// Getters and Setters
string Dungeon::getRank() const {
    return rank;
}
void Dungeon::setRank(const string& rank) {
    cout << "Dungeon rank set." << endl;
    this->rank = rank;
}
double Dungeon::getDiffScaling() const {
    return diffScaling;
}
void Dungeon::setDiffScaling(double diffScaling) {
    cout << "Dungeon diff scaling set." << endl;
    this->diffScaling = diffScaling;
}
int Dungeon::getMinPlayerLevel() const {
    return minPlayerLevel;
}
void Dungeon::setMinPlayerLevel(int minPlayerLevel) {
    this->minPlayerLevel = minPlayerLevel;
    cout << "Dungeon min player level set." << endl;
}
int Dungeon::getMinMobLevel() const {
    return minMobLevel;
}
void Dungeon::setMinMobLevel(int minMobLevel) {
    this->minMobLevel = minMobLevel;
    cout << "Dungeon min mob level set." << endl;
}
int Dungeon::getMaxMobLevel() const {
    return maxMobLevel;
}
void Dungeon::setMaxMobLevel(int maxMobLevel) {
    this->maxMobLevel = maxMobLevel;
    cout << "Dungeon max mob level set." << endl;
}
int Dungeon::getEntryCost() const {
    return entryCost;
}
void Dungeon::setEntryCost(int entryCost) {
    this->entryCost = entryCost;
    cout << "Dungeon entry cost set." << endl;
}
int Dungeon::getChamberCount() const {
    return chamberCount;
}
void Dungeon::setChamberCount(int chamberCount) {
    this->chamberCount = chamberCount;
    cout << "Dungeon chamber count set." << endl;
}
bool Dungeon::isDoubleDungeon() const {
    return doubleDungeon;
}
void Dungeon::setDoubleDungeon(bool doubleDungeon) {
    this->doubleDungeon = doubleDungeon;
    cout << "Dungeon double dungeon set." << endl;
}
int Dungeon::getGoldReward() const {
    return goldReward;
}
void Dungeon::setGoldReward(int goldReward) {
    this->goldReward = goldReward;
    cout << "Dungeon gold reward set." << endl;
}
int Dungeon::getExpReward() const {
    return expReward;
}
void Dungeon::setExpReward(int expReward) {
    this->expReward = expReward;
    cout << "Dungeon exp reward set." << endl;
}
int Dungeon::getGoldPenalty() const {
    return goldPenalty;
}
void Dungeon::setGoldPenalty(int goldPenalty) {
    this->goldPenalty = goldPenalty;
    cout << "Dungeon gold penalty set." << endl;
}
int Dungeon::getExpPenalty() const {
    return expPenalty;
}
void Dungeon::setExpPenalty(int expPenalty) {
    this->expPenalty = expPenalty;
    cout << "Dungeon exp penalty set." << endl;
}
queue<Chamber*> Dungeon::getChambers() const {
    return chambers;
}
void Dungeon::setChambers(const queue<Chamber*>& chambers) {
    this->chambers = chambers;
    cout << "Dungeon chambers set." << endl;
}
void Dungeon::addChamber(Chamber* chamber) {
    chambers.push(chamber);
    cout << "Chamber added to dungeon." << endl;
}
bool Dungeon::checkDungeonFinished() {
    if (chamberLeft == 0) {
        return true;
    }
    return false;
}
vector<Item*> Dungeon::getNewItems() {
    return newItems;
}
void Dungeon::addNewItem(Item* item) {
    newItems.push_back(item);
    cout << "New item added to dungeon." << endl;
}
void Dungeon::nextChamber() {
    if (!chambers.empty()) {
        chambers.pop();
        chamberIdCounter++;
        chamberLeft--;
    }
    cout << "Next chamber." << endl;
}

int Dungeon::getChamberLeft() {
    return chamberLeft;
}

bool Dungeon::checkLose() {
    if (chambers.empty()) {
        return false;
    }
    if (!chambers.empty()) {
        Chamber* currentChamber = chambers.front();
        if (currentChamber->getBattle()->getAllies().empty()) {
            return true;
        }
        return false;
    }
    return true;
}
Chamber* Dungeon::getCurrentChamber() {
    if (!chambers.empty()) {
        return chambers.front();
    } 
    cout << "No current chamber available.";
    throw ChamberLogicException("No current chamber available.");
}
void Dungeon::setChamberLeft(int chamberLeft) {
    this->chamberLeft = chamberLeft;
    cout << "Dungeon chamber left set." << endl;
}
void Dungeon::addNewItemCount() {
    newItemCount++;
    cout << "New item count incremented." << endl;
}
void Dungeon::resetInventory() {
    queue<Unit*> alliesCopy = queue<Unit*>(allies);
    int i = 0;
    while (!alliesCopy.empty()) {
        Inventory* allyInventory = new Inventory(*initialInventory[i]);
        dynamic_cast<Character*>(alliesCopy.front())->setInventory(allyInventory);
        alliesCopy.pop();
        i++;
    }
    newItemCount = 0;
    cout << "Dungeon inventory reset." << endl;
}