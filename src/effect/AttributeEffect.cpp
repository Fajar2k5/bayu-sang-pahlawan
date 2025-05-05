#include "../../include/effect/AttributeEffect.hpp"

AttributeEffect::AttributeEffect() : Effect() {
    this->effectType = "attribute";
    this->attributeName = "";
    this->bonus = 0;
    this->multiplier = 1;
}

AttributeEffect::AttributeEffect(string id, string name, int level, string description, Unit* source, int duration, string attributeName, int bonus, float multiplier) : 
                Effect(id, name, level, "attribute", description, source, duration) {
    this->attributeName = attributeName;
    this->bonus = bonus;
    this->multiplier = multiplier;
}

AttributeEffect::AttributeEffect(const AttributeEffect& other) : Effect(other) {
    this->attributeName = other.attributeName;
    this->bonus = other.bonus;
    this->multiplier = other.multiplier;
}

AttributeEffect::~AttributeEffect() {}

AttributeEffect& AttributeEffect::operator=(const AttributeEffect& other) {
    Effect::operator=(other);
    this->attributeName = other.attributeName;
    this->bonus = other.bonus;
    this->multiplier = other.multiplier;
    return *this;
}

void AttributeEffect::display() const {
        cout << "Id: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    cout << "Level: " << this->level << endl;
    cout << "Effect Type: " << this->effectType << endl;
    cout << "Description: " << this->description << endl;
    cout << "Source: " << ((this->source != nullptr)? this->source->getName() : "No Source") << endl;
    cout << "Duration: " << this->duration << endl;
    cout << "Remaining Duration: " << this->remainingDuration << endl;
}

void AttributeEffect::apply(Unit& target) {
    if (this->intAttrFuncs.find(this->attributeName) != this->intAttrFuncs.end()) {
        this->intAttrFuncs[this->attributeName](&target).addBonus(this->name + to_string(this->bonus) + to_string(this->level), this->bonus * this->level);
        this->intAttrFuncs[this->attributeName](&target).addMultiplier(this->name + to_string(this->multiplier) + to_string(this->level), this->multiplier * this->level);
    } else if (this->floatAttrFuncs.find(this->attributeName) != this->floatAttrFuncs.end()) {
        this->intAttrFuncs[this->attributeName](&target).addBonus(this->name + to_string(this->bonus) + to_string(this->level), this->bonus * this->level);
        this->intAttrFuncs[this->attributeName](&target).addMultiplier(this->name + to_string(this->multiplier) + to_string(this->level), this->multiplier * this->level);
    }
}

void AttributeEffect::onTick(Unit& target) {}

void AttributeEffect::remove(Unit& target) {
    if (this->intAttrFuncs.find(this->attributeName) != this->intAttrFuncs.end()) {
        this->intAttrFuncs[this->attributeName](&target).removeBonus(this->name + to_string(this->bonus) + to_string(this->level));
        this->intAttrFuncs[this->attributeName](&target).removeMultiplier(this->name + to_string(this->multiplier) + to_string(this->level));
    } else if (this->floatAttrFuncs.find(this->attributeName) != this->floatAttrFuncs.end()) {
        this->intAttrFuncs[this->attributeName](&target).removeBonus(this->name + to_string(this->bonus) + to_string(this->level));
        this->intAttrFuncs[this->attributeName](&target).removeMultiplier(this->name + to_string(this->multiplier) + to_string(this->level));
    }
}

unique_ptr<Effect> AttributeEffect::clone() const {
    return make_unique<AttributeEffect>(*this);
}

using ModifierFuncInt = std::function<Attribute<int>&(Unit*)>;
using ModifierFuncFloat = std::function<Attribute<float>&(Unit*)>;

unordered_map<string, ModifierFuncInt> AttributeEffect::intAttrFuncs= {
    { "maxhealth", [](Unit* u) -> Attribute<int>& { return u->getMaxHealth(); } },
    { "healthregen", [](Unit* u) -> Attribute<int>& { return u->getHealthRegen(); } },
    { "maxmana", [](Unit* u) -> Attribute<int>& { return u->getMaxMana(); } },
    { "manaregen", [](Unit* u) -> Attribute<int>& { return u->getManaRegen(); } },
    { "attackdamage", [](Unit* u) -> Attribute<int>& { return u->getattackDamage(); } },
    { "strength", [](Unit* u) -> Attribute<int>& { return u->getStats().getStrength(); } },
    { "agility", [](Unit* u) -> Attribute<int>& { return u->getStats().getAgility(); } },
    { "intelligence", [](Unit* u) -> Attribute<int>& { return u->getStats().getIntelligence(); } }
};
unordered_map<string, ModifierFuncFloat> AttributeEffect::floatAttrFuncs= {
    { "defense", [](Unit* u) -> Attribute<float>& { return u->getDefense(); } }
};