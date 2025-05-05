#include "../../../include/unit/mob/bossmob.hpp"
#include "../../../include/unit/mob/mob.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

BossMob::BossMob() : Mob() {
    this->raged = false;
}

BossMob::BossMob(string name, int level, int maxHealth, int maxMana, int healthRegen,
    int manaRegen, int attackDamage, float defense, int str, int dex, int intel, vector<Skill*> skills,
    char rank, int healValue, int expDrop) : Mob(name, level, maxHealth, maxMana, healthRegen,
    manaRegen, attackDamage, defense, str, dex, intel, skills, rank, healValue, expDrop) 
{
    this->raged = false;
}

BossMob::~BossMob() {
}

BossMob::BossMob(const BossMob& other) : Mob(other) {
    this->raged = other.raged;
}

string BossMob::getMobType() {
    return "Boss";
}

bool BossMob::isRaged() {
    return this->raged;
}

void BossMob::rage() {
    this->raged = true;
    this->attackDamage.addMultiplier("Rage", 1.5);
    this->defense.addMultiplier("Rage", 1.5);
    // this->currentHealth += this->healValue;
    // if (this->currentHealth > this->maxHealth.calculateValue()) {
    //     this->currentHealth = this->maxHealth.calculateValue();
    // }
}

void BossMob::decideMove(Unit& enemy) {
    if (this->getCurrentHealth() <= (this->getMaxHealth().calculateValue()/5))
    {
        rage();
        return;
    }
    
    if (skills.empty()) {
        attack(enemy);
        return;
    }

    double randomChance = getRandomDouble();

    if (randomChance <= 5) {
        this->heal((int) (this->healValue * this->getStats().getIntelligence().calculateValue())/4);
        return;
    }

    double totalChance = 0.0;
    for (double chance : skillChance) {
        totalChance += chance;
    }

    double cumulative = 0.0;
    for (size_t i = 0; i < skills.size(); ++i) {
        cumulative += skillChance[i] / totalChance * 100.0; 
        if (randomChance <= cumulative) {
            skills[i]->use(*this, enemy);
            BattleLogs::addLog(this->getName() + " used " + skills[i]->getName() + "\non" + enemy.getName());
            return;
        }
    }

    attack(enemy);
}

void BossMob::display() {
    cout << "Boss Mob" << endl;
    cout << "Name : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Mob Type : " << this->getMobType() << endl;
    cout << "Raged : " << (this->raged ? "Yes" : "No") << endl;
}

BossMob* BossMob::clone() const {
    return new BossMob(*this);
}
