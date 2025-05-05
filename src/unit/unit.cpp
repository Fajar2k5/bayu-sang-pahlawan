#include "../../include/unit/unit.hpp"
// #include "../../include/unit/attribute.hpp"
// #include "../../include/unit/stats.hpp"
// #include "../../include/skill/Skill.hpp"
// #include "../../include/effect/Effect.hpp"

Unit::Unit() {
    this->name = "";
    this->level = 1;
    this->currentHealth = 100;
    this->currentMana = 40;
    this->maxHealth = Attribute<int>(100);
    this->maxMana = Attribute<int>(40);
    this->healthRegen = Attribute<int>(5);
    this->manaRegen = Attribute<int>(2);
    this->stats = Stats(10,10,10);
    this->defense = Attribute<float>(20);
    // this->attackDamage = (stats.getStrength().calculateValue()) + (stats.getAgility().calculateValue()) + (stats.getIntelligence().calculateValue());
}

Unit::Unit(string name, int level, int maxHealth, int maxMana, int healthRegen,
    int manaRegen, int attackDamage, float defense, int str, int agi, int intel, vector<Skill*> skills)
{
    this->name = name;
    this->level = level;
    this->maxHealth = Attribute<int>(maxHealth);
    this->maxMana = Attribute<int>(maxMana);
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
    this->healthRegen = Attribute<int>(healthRegen);
    this->manaRegen = Attribute<int>(manaRegen);
    this->attackDamage = Attribute<int>(5*str);
    this->defense = Attribute<float>(defense);
    this->stats = Stats(str, agi, intel);
    for (auto it = skills.begin(); it != skills.end(); ++it)
    {
        this->skills.push_back(*it);
    }
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it)
    {
        this->activeEffects.push_back(*it);
    }
}

Unit::Unit(const Unit& other) {
    this->name = other.name;
    this->level = other.level;
    this->currentHealth = other.currentHealth;
    this->currentMana = other.currentMana;
    this->maxHealth = other.maxHealth;
    this->maxMana = other.maxMana;
    this->healthRegen = other.healthRegen;
    this->manaRegen = other.manaRegen;
    this->attackDamage = other.attackDamage;
    this->defense = other.defense;
    this->stats = other.stats;
    for (auto it = other.skills.begin(); it != other.skills.end(); ++it)
    {
        this->skills.push_back(*it);
    }
    for (auto it = other.activeEffects.begin(); it != other.activeEffects.end(); ++it)
    {
        this->activeEffects.push_back(*it);
    }
}

Unit::~Unit() {

}

Unit& Unit::operator=(const Unit& other) {
    this->name = other.name;
    this->level = other.level;
    this->currentHealth = other.currentHealth;
    this->currentMana = other.currentMana;
    this->maxHealth = other.maxHealth;
    this->maxMana = other.maxMana;
    this->healthRegen = other.healthRegen;
    this->manaRegen = other.manaRegen;
    this->attackDamage = other.attackDamage;
    this->defense = other.defense;
    this->stats = other.stats;
    this->skills = other.skills;
    this->activeEffects = other.activeEffects;
    return *this;
}

string Unit::getName() {
    return this->name;
}

void Unit::setName(string newName) {
    this->name = newName;
}

int Unit::getLevel() {
    return this->level;
}

int Unit::getCurrentHealth() {
    return this->currentHealth;
}

int Unit::getCurrentMana() {
    return this->currentMana;
}

Attribute<int>& Unit::getMaxHealth() {
    return this->maxHealth;
}

Attribute<int>& Unit::getHealthRegen() {
    return this->healthRegen;
}

Attribute<int>& Unit::getMaxMana() {
    return this->maxMana;
}

Attribute<int>& Unit::getManaRegen() {
    return this->manaRegen;
}

Attribute<float>& Unit::getDefense() {
    return this->defense;
}

Attribute<int>& Unit::getattackDamage()  {
    return this->attackDamage;
}

vector<Skill*> Unit::getSkills() {
    return this->skills;
}

Stats Unit::getStats() {
    return this->stats;
}

void Unit::attack(Unit& enemy) {
    int damage = this->getattackDamage().calculateValue();
    BattleLogs::addLog(this->getName() + " dealt\n" + to_string(damage) + " damage\n" + "to " + enemy.getName());
    enemy.takeDamage(damage);
}

void Unit::takeDamage(int enemyDamage) {
    if (godMode)
    {
        return;
    }
    if (effectsHasFlag("invisible")) {
        BattleLogs::addLog(this->getName() + " is invisible!\n");
        return;
    }
    int damageTaken = calculateDamage(enemyDamage, this->defense.calculateValue());
    this->currentHealth -= damageTaken;
    if (this->effectsHasFlag("undying") && this->currentHealth <= 0) {
        this->currentHealth = 1;
        BattleLogs::addLog(this->getName() + " took\n" + to_string(damageTaken) + " damage\n");
        BattleLogs::addLog(this->getName() + " died\n" + "but it refused\n");
    } else {
        BattleLogs::addLog(this->getName() + " took\n" + to_string(damageTaken) + " damage\n");
    }
    if (this->currentHealth <= 0)
    {
        this->currentHealth = 0;
        BattleLogs::addLog(this->getName() + " has died\n");
    }
    else
    {
        BattleLogs::addLog(this->getName() + " has " + to_string(this->currentHealth) + " health left\n");
    }
}

int Unit::calculateDamage(int attackDamage, float defense) {
    if (godMode)
    {
        return 0;
    }
    float k = 50;
    return (int) attackDamage * (1.0 / (1.0 + (defense / k)));
}

void Unit::heal(int healValue) {
    BattleLogs::addLog(this->getName() + " healed for " + std::to_string(healValue));
    if (this->currentHealth + healValue > this->maxHealth.calculateValue())
    {
        this->currentHealth = this->maxHealth.calculateValue();
        return;
    }
    this->currentHealth += healValue;
}

void Unit::restoreMana(int manaValue) {
    if (this->currentMana + manaValue > this->maxMana.calculateValue())
    {
        this->currentMana = this->maxMana.calculateValue();
        return;
    }
    if (this->currentMana + manaValue < 0) {
        this->currentMana = 0;
        return;
    }
    this->currentMana += manaValue;
}

bool Unit::canUseSkill(Skill skill)
{
    return this->currentMana >= skill.getManaCost();
}

void Unit::useSkill(Skill* usedSkill, Unit& target) {
    usedSkill->use(*this, target);
}

void Unit::addSkill(Skill* newSkill) {
    this->skills.push_back(newSkill);
}

void Unit::removeSkill(Skill* deleteSkill) {
    for (auto it = skills.begin(); it != skills.end(); ++it) {
        if ((*it)->getId() == deleteSkill->getId()) {
            skills.erase(it);
            return;
        }
    }
}

void Unit::addEffect(Effect* newEffect) {
    this->activeEffects.push_back(newEffect);
    newEffect->apply(*this);
}

void Unit::removeEffect(Effect* deleteEffect) {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        if ((*it)->getId() == deleteEffect->getId() && (*it)->getLevel() == deleteEffect->getLevel()) {
            deleteEffect->remove(*this);
            activeEffects.erase(it);
            return;
        }
    }
}

bool Unit::effectsHasFlag(string flag) {
    for (Effect* effect : activeEffects) {
        FlagEffect* flagEffect = dynamic_cast<FlagEffect*>(effect);
        if (flagEffect != nullptr && flagEffect->getFlag() == flag) {
            return true;
        }
    }
    return false;
}

void Unit::nextTurn() {
    if (godMode)
    {
        this->restoreMana((this->maxMana.calculateValue() - this->currentMana));
        return;
    }
    this->heal(healthRegen.calculateValue());
    this->restoreMana(manaRegen.calculateValue());
    for (Effect* effect : activeEffects)
    {
        effect->onTick(*this);
        if (effect->getRemainingDuration() <= 0) {
            removeEffect(effect);
        }
    }
}

void Unit::reset() {
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
    this->activeEffects.clear();
}

string Unit::generateHealthBar() {
    const std::string RESET = "\033[0m";
    const std::string GREEN = "\033[38;5;22m";
    const std::string RED = "\033[38;5;88m";

    double ratio = static_cast<double>(this->currentHealth) / this->maxHealth.calculateValue();
    
    // Hitung jumlah bar yang terisi
    int filledBars = static_cast<int>(round(ratio * 20));
    filledBars = std::max(0, std::min(filledBars, 20)); 
    int emptyBars = 20 - filledBars;

    std::string color = this->getUnitType() == "Mob" ? RED : GREEN;
    std::string barChar = u8"▇";
    std::string healthBar = "|" + color;

    for (int i = 0; i < filledBars; ++i) {
        healthBar += barChar;
    }
    healthBar += RESET;

    for (int i = 0; i < emptyBars; ++i) {
        healthBar += " ";
    }

    healthBar += "| " + std::to_string(currentHealth) + "/" +
                std::to_string(maxHealth.calculateValue());

    return healthBar;
}

string Unit::generateManaBar() {
    const std::string RESET = "\033[0m";
    const std::string BLUE = "\033[38;5;17m";

    double ratio = static_cast<double>(this->currentMana) / this->maxMana.calculateValue();
    
    int filledBars = static_cast<int>(round(ratio * 20));
    filledBars = std::max(0, std::min(filledBars, 20));
    int emptyBars = 20 - filledBars;

    std::string color = BLUE;
    std::string barChar = u8"▇";

    std::string manaBar = "|" + color;

    for (int i = 0; i < filledBars; ++i) {
        manaBar += barChar;
    }

    manaBar += RESET;

    for (int i = 0; i < emptyBars; ++i) {
        manaBar += " ";
    }

    manaBar += "| " + std::to_string(currentMana) + "/" +
               std::to_string(maxMana.calculateValue());

    return manaBar;
}

void Unit::display() {
    string upperName = this->name;
    for (char& c : upperName) {
        c = toupper(c);
    }
    cout << "          " << upperName << endl;
    cout << this->generateHealthBar() << endl;
    cout << this->generateManaBar() << endl;
    cout << "Level : " << this->level << endl;
    for (auto Effect : this->activeEffects) {
        cout << " - " << Effect->getName() << ", " << Effect->getDescription() << " (" << Effect->getRemainingDuration() << " turn)" << endl;
    }
}

void Unit::viewCharStats() {
    cout << "===================[ STATS ]====================" << endl;
    cout << "Name           : " << this->name << endl;
    cout << "Level          : " << this->level << endl;
    cout << "Max HP         : " << this->maxHealth.calculateValue() << endl;
    cout << "Max Mana       : " << this->maxMana.calculateValue() << endl;
    cout << "Health Regen   : " << this->healthRegen.calculateValue() << endl;
    cout << "Mana Regen     : " << this->manaRegen.calculateValue() << endl;
    cout << "Strength       : " << this->stats.getStrength().calculateValue() << endl;
    cout << "Agility        : " << this->stats.getAgility().calculateValue() << endl;
    cout << "Intelligence   : " << this->stats.getIntelligence().calculateValue() << endl;
    cout << "Defense        : " << this->defense.calculateValue() << endl;
    cout << "===============[ SKILL LEARNED ]================" << endl;
    for (auto skill : this->skills) {
        cout << skill->getName() << endl;
    }
}