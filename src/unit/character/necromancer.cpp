#include "../../include/unit/character/necromancer.hpp"
#include "../../include/unit/character/character.hpp"
#include "../../include/unit/unit.hpp"
#include "../../include/unit/attribute.hpp"
#include "../../include/unit/stats.hpp"

Necromancer::Necromancer() : Character() {
    this->summonChance = 0.5;
}

Necromancer::Necromancer(string name, string type, int level, int currentHealth, int currentMana, int maxHealth, int maxMana, int healthRegen,
                         int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill> skills, vector<Effect> activeEffects,
                         int exp, int mastery, int gold, Inventory *inventory, vector<Mob> summons, double summonChance) : 
                         Character(name, type, level, currentHealth, currentMana, maxHealth,
                                   maxMana, healthRegen, manaRegen, attackDamage, defense,
                                   str, dex, intel, skills, activeEffects,
                                   exp, mastery, gold, inventory) {
    this->summons = summons;
    this->summonChance = summonChance;
}

Necromancer::~Necromancer() {
}

Necromancer::Necromancer(const Necromancer& other) : Character(other) {
    this->summons = other.summons;
    this->summonChance = other.summonChance;
}

vector<Mob> Necromancer::getSummons() {
    return this->summons;
}

double Necromancer::getSummonChance() {
    return this->summonChance;
}

void Necromancer::attack(Unit enemy) {
    // Character Attack
    int damage = calculateDamage(this->getattackDamage().calculateValue(), enemy.getDefense().calculateValue());
    enemy.takeDamage(damage);
    // Random Summon Attack
    if (summons.empty()) return;
    srand(time(0));
    int randomIdx = rand() % summons.size();
    Unit& randomSummon = summons.at(randomIdx);
    int damage = calculateDamage(randomSummon.getattackDamage().calculateValue(), enemy.getDefense().calculateValue());
    enemy.takeDamage(damage);
}

int calculateDamage(int attackDamage, float defense) {
    float k = 10;
    return (int) attackDamage * (1.0 / (1.0 + (defense / k)));
}

void Necromancer::takeDamage(int damage) {
    if (!summons.empty()) {
        for (Mob& summon : summons) {
            if (summon.getCurrentHealth() > 0) {
                int reducedDamage = calculateDamage(damage, summon.getDefense().calculateValue());
                summon.takeDamage(reducedDamage);
                return; // Damage sudah dialihkan ke summon, selesai
            }
        }
    }
    
    // Kalau tidak ada summon hidup, atau semua summon mati
    int reducedDamage = calculateDamage(damage, this->getDefense().calculateValue());
    this->currentHealth -= reducedDamage;
}

void Necromancer::levelUp() {
    this->level++;
    this->maxHealth.addBase(10);
    this->maxMana.addBase(5);
    this->attackDamage.addBase(5);
    this->defense.addBase(1);
    this->summonChance += 0.02;
}

void Necromancer::reset() {
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
    this->summons.clear();
}

void Necromancer::display() {
    cout << "Necromancer NIH BOSS" << endl;
    cout << "Nama : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Summon Chance : " << this->summonChance * 100.0 << "%" << endl;
}