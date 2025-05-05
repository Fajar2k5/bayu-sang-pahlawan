#include "../../include/skill/Skill.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

Skill::Skill() {
    this->id = "None";
    this->name = "No Name";
    this->targetType = "self";
    this->description = "No Description";
    this->manaCost = 0;
    this->masteryCost = 0;
    this->damageSource = nullptr;
    this->damageAmplifier = nullptr;
}

Skill::Skill(string id, string name, string targetType, string description, int manaCost, int masteryCost, unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier, vector<pair<unique_ptr<Effect>, double>> effectChances) {
    this->id = id;
    this->name = name;
    this->targetType = targetType;
    this->description = description;
    this->manaCost = manaCost;
    this->masteryCost = masteryCost;
    this->damageSource = move(damageSource);
    this->damageAmplifier = move(damageAmplifier);
    for (auto it = effectChances.begin(); it != effectChances.end(); ++it) {
        this->effectChances.push_back(pair(it->first->clone(), it->second));
    }
}

Skill::Skill(const Skill& other) {
    this->name = other.name;
    this->targetType = other.targetType;
    this->description = other.description;
    this->manaCost = other.manaCost;
    this->masteryCost = other.masteryCost;
    this->damageSource = (other.damageSource ? other.damageSource->clone() : nullptr);
    this->damageAmplifier = (other.damageAmplifier ? other.damageAmplifier->clone() : nullptr);
    for (auto it = other.effectChances.begin(); it != other.effectChances.end(); ++it) {
        this->effectChances.push_back(pair(it->first->clone(), it->second));
    }
}

Skill::~Skill() {}

Skill& Skill::operator=(const Skill& other) {
    this->name = other.name;
    this->targetType = other.targetType;
    this->description = other.description;
    this->manaCost = other.manaCost;
    this->masteryCost = other.masteryCost;
    this->damageSource = (other.damageSource ? other.damageSource->clone() : nullptr);
    this->damageAmplifier = (other.damageAmplifier ? other.damageAmplifier->clone() : nullptr); 
    this->effectChances.clear();
    for (auto it = other.effectChances.begin(); it != other.effectChances.end(); ++it) {
        this->effectChances.push_back(pair(it->first->clone(), it->second));
    }
    return *this;
}

// bool Skill::operator==(const Skill& other) const {
//     if (this->getId() == other.getId()) return true;
//     else return false;
// }

string Skill::getId() const {return this->id; }
string Skill::getName() const { return this->name; }
string Skill::getTargetType() const { return this->targetType; }
string Skill::getDescription() const { return this->description; }
int Skill::getManaCost() const { return this->manaCost; }
int Skill::getMasteryCost() const { return this->masteryCost; }
int Skill::getDamage(Unit& caster) const { 
    int damage = 0;
    if (this->damageSource != nullptr) {
        damage = this->damageSource->calculate(caster);
    }
    if (this->damageAmplifier != nullptr) {
        damage = (int) (damage * this->damageAmplifier->calculate(caster));
    }
    return damage; 
}
vector<pair<unique_ptr<Effect>, double>>& Skill::getEffectChances() { return this->effectChances; }

void Skill::use(Unit& caster, Unit& target) {
    caster.restoreMana(-this->getManaCost());
    BattleLogs::addLog(target.getName() + " used up " + to_string(this->getManaCost()) + " mana");
    int damage = this->getDamage(caster);
    if (damage != 0) target.takeDamage(damage);
    srand(static_cast<unsigned int>(time(nullptr)));
    for (auto it = this->effectChances.begin(); it != this->effectChances.end(); ++it) {
        int random = rand() % 101;
        if (random <= it->second) {
            Effect* effect = it->first->clone().release();
            effect->setSource(&caster);
            target.addEffect(effect);
            BattleLogs::addLog(caster.getName() + " used " + this->name + " on " + target.getName() + " and applied effect: " + effect->getName());
        }
    }
}

void Skill::display() const {
    cout << "Id: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    cout << "Target Type: " << this->targetType << endl;
    cout << "Description: " << this->description << endl;
    cout << "Mana Cost: " << this->manaCost << endl;
    cout << "Mastery Cost: " << this->masteryCost << endl;
    cout << "Effect Chances: " << endl;
    for (auto it = this->effectChances.begin(); it != this->effectChances.end(); ++it) {
        it->first->display();
        cout << "Chance: " << it->second << endl;
    }
}