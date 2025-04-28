#include "../../include/skill/Skill.hpp"

#include <cstdlib>
#include <ctime>

Skill::Skill() {
    this->id = "";
    this->name = "No Name";
    this->targetType = "self";
    this->description = "No Description";
    this->manaCost = 0;
    this->masteryCost = 0;
    this->damageSource = nullptr;
    this->damageAmplifier = nullptr;
}

Skill::Skill(string id, string name, string targetType,string description, int manaCost, int masteryCost, unique_ptr<ISource> damageSource, unique_ptr<IAmplifier> damageAmplifier) {
    this->id = id;
    this->name = name;
    this->targetType = targetType;
    this->description = description;
    this->manaCost = manaCost;
    this->masteryCost = masteryCost;
    this->damageSource = move(damageSource);
    this->damageAmplifier = move(damageAmplifier);
}

Skill::Skill(const Skill& other) {
    this->name = other.name;
    this->targetType = other.targetType;
    this->description = other.description;
    this->manaCost = other.manaCost;
    this->masteryCost = other.masteryCost;
    this->damageSource = (other.damageSource ? other.damageSource->clone() : nullptr);
    this->damageAmplifier = (other.damageAmplifier ? other.damageAmplifier->clone() : nullptr); 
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
    return *this;
}

// bool Skill::operator==(const Skill& other) const {
//     if (this->getId() == other.getId()) return true;
//     else return false;
// }

string Skill::getName() const { return this->name; }
string Skill::getTargetType() const { return this->targetType; }
string Skill::getDescription() const { return this->description; }
int Skill::getManaCost() const { return this->manaCost; }
int Skill::getMasteryCost() const { return this->masteryCost; }
int Skill::getDamage(Unit& caster) const { return this->damageSource->calculate(caster) * this->damageAmplifier->calculate(caster); }
vector<pair<Effect, double>> Skill::getEffectChances() const { return this->effectChances; }

void Skill::use(Unit& caster, Unit& target) {
    int damage = this->getDamage(caster);
    target.takeDamage(damage);
    srand(static_cast<unsigned int>(time(nullptr)));
    for (pair<Effect, double> effectChance : this->effectChances) {
        int random = rand() % 101;
        if (random <= effectChance.second) {
            target.addEffect(effectChance.first);
        }
    }
}

void Skill::display() const {

}