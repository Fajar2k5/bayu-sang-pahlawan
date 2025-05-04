#include "../../../include/unit/character/necromancer.hpp"
#include "../../../include/unit/character/character.hpp"
#include "../../../include/unit/unit.hpp"
#include "../../../include/unit/attribute.hpp"
#include "../../../include/unit/stats.hpp"

SkillTree Necromancer::skillTree;

Necromancer::Necromancer() : Character()
{
    this->summonChance = 50;
}

Necromancer::Necromancer(string name, int level, int maxHealth, int maxMana, int healthRegen,
    int manaRegen, float defense, int str, int dex, int intel, vector<Skill*> skills,
    int exp, int mastery, int gold, Inventory *inventory, int expToLevelUp, vector<Mob*> summons, double summonChance) : Character(name, level, maxHealth,
                                                                                                                                     maxMana, healthRegen, manaRegen, 0, defense,
                                                                                                                                     str, dex, intel, skills,
                                                                                                                                     exp, mastery, gold, inventory, expToLevelUp)
{
    this->summons = summons;
    this->summonChance = summonChance;
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + 1.2 * this->stats.getIntelligence().calculateValue());
}

Necromancer::~Necromancer()
{

}

Necromancer::Necromancer(const Necromancer &other) : Character(other)
{
    this->summons = other.summons;
    this->summonChance = other.summonChance;
}

string Necromancer::getCharacterType() {
    return "Necromancer";
}

SkillTree Necromancer::getSkillTree() {
    return Necromancer::skillTree;
}

void Necromancer::setSkillTree(SkillTree skillTree) {
    Necromancer::skillTree = skillTree;
}

vector<Mob *> Necromancer::getSummons()
{
    return this->summons;
}

double Necromancer::getSummonChance()
{
    return this->summonChance;
}

void Necromancer::attack(Unit &enemy)
{
    // Character Attack
    int damage = calculateDamage(this->getattackDamage().calculateValue(), enemy.getDefense().calculateValue());
    enemy.takeDamage(damage);
    // Random Summon Attack
    if (enemy.getUnitType() == "Mob" && summons.size() < 2)
    {
        srand(time(0));
        double randomChance = (static_cast<double>(rand()) / RAND_MAX) * 100.0;
        if (randomChance <= this->summonChance)
        {
            Mob *mobEnemy = dynamic_cast<Mob *>(&enemy);
            Mob *newSummon;
            if (mobEnemy->getMobType() == "Basic")
                newSummon = new BasicMob(dynamic_cast<BasicMob &>(enemy));
            else {
                newSummon = new BossMob(dynamic_cast<BossMob &>(enemy));
            }
            summons.push_back(newSummon);
            return;
        }
        return;
    }
    srand(time(0));
    int randomIdx = rand() % summons.size();
    Unit &randomSummon = *summons.at(randomIdx);
    damage = calculateDamage(randomSummon.getattackDamage().calculateValue(), enemy.getDefense().calculateValue());
    enemy.takeDamage(damage);
}


void Necromancer::takeDamage(int damage)
{
    if (!summons.empty())
    {
        for (int i = 0; i < summons.size(); i++)
        {
            if (summons.at(i)->getCurrentHealth() > 0)
            {
                int reducedDamage = calculateDamage(damage, summons.at(i)->getDefense().calculateValue());
                summons.at(i)->takeDamage(reducedDamage);
                return; // Damage sudah dialihkan ke summon, selesai
            }
        }
    }

    // Kalau tidak ada summon hidup, atau semua summon mati
    int reducedDamage = calculateDamage(damage, this->getDefense().calculateValue());
    this->currentHealth -= reducedDamage;
}

void Necromancer::levelUp()
{
    this->level++;
    this->maxHealth.addBase(10);
    this->maxMana.addBase(5);
    this->defense.addBase(5);
    this->summonChance += 1;
    this->stats.getStrength().addBase(2);
    this->stats.getAgility().addBase(2);
    this->stats.getIntelligence().addBase(4);
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + 1.2 * this->stats.getIntelligence().calculateValue());
    this->exp -= this->expToLevelUp;
    this->expToLevelUp = this->expToLevelUp * 1.2;
    this->mastery = ((int) level / 3) + 1; 
}

void Necromancer::reset()
{
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
    this->summons.clear();
}

void Necromancer::display()
{
    cout << "Necromancer NIH BOSS" << endl;
    cout << "Nama : " << this->name << endl;
    cout << "Level : " << this->level << endl;
    cout << "Summon Chance : " << this->summonChance << "%" << endl;
    Character::display();
}

Necromancer *Necromancer::clone() const
{
    return new Necromancer(*this);
}