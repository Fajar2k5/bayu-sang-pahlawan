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
    int damage = this->getattackDamage().calculateValue();
    BattleLogs::addLog(this->getName() + " dealt\n" + to_string(damage) + " damage\n" + "to " + enemy.getName());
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
            if (mobEnemy->getMobType() == "Basic") {
                newSummon = new BasicMob(dynamic_cast<BasicMob &>(enemy));
                newSummon->heal(9999999999999);
                newSummon->setName("Summon " + newSummon->getName());
            }
            else {
                newSummon = new BossMob(dynamic_cast<BossMob &>(enemy));
                newSummon->heal(9999999999999);
                newSummon->setName("Summon " + newSummon->getName());
            }
            summons.push_back(newSummon);
            BattleLogs::addLog(this->getName() + " summoned\n" + newSummon->getName() + "\n");
            return;
        }
        return;
    }
    srand(time(0));
    int randomIdx = rand() % summons.size();
    Unit &randomSummon = *summons.at(randomIdx);
    damage = randomSummon.getattackDamage().calculateValue();
    BattleLogs::addLog(randomSummon.getName() + " dealt\n" + to_string(damage) + " damage\n" + "to " + enemy.getName());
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
                BattleLogs::addLog(this->getName() + " The summoned " + summons.at(i)->getName() + " took the damage\nfor Necromancer " + this->getName());
                int reducedDamage = damage;
                summons.at(i)->takeDamage(reducedDamage);
                if (summons.at(i)->getCurrentHealth() <= 0)
                {
                    BattleLogs::addLog(summons.at(i)->getName() + " has died\n");
                    summons.erase(summons.begin() + i);
                }
                else
                {
                    BattleLogs::addLog(summons.at(i)->getName() + " has " + to_string(summons.at(i)->getCurrentHealth()) + " health left\n");
                }
                return; // Damage sudah dialihkan ke summon, selesai
            }
        }
    }

    // Kalau tidak ada summon hidup, atau semua summon mati
    int reducedDamage = calculateDamage(damage, this->getDefense().calculateValue());
    this->currentHealth -= reducedDamage;
    BattleLogs::addLog(this->getName() + " took\n" + to_string(reducedDamage) + " damage\n");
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

void Necromancer::levelUp()
{
    this->level++;
    this->maxHealth.addBase(10);
    this->maxMana.addBase(5);
    this->defense.addBase(5);
    if (summonChance <= 75) this->summonChance += 1;
    this->stats.getStrength().addBase(2);
    this->stats.getAgility().addBase(2);
    this->stats.getIntelligence().addBase(4);
    this->attackDamage = Attribute<int>(this->stats.getStrength().calculateValue() + this->stats.getAgility().calculateValue() + 1.2 * this->stats.getIntelligence().calculateValue());
    this->exp -= this->expToLevelUp;
    this->expToLevelUp = this->expToLevelUp * 1.1;
    this->mastery += (((int) level / 3) + 1); 
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
}

void Necromancer::reset()
{
    this->currentHealth = this->maxHealth.calculateValue();
    this->currentMana = this->maxMana.calculateValue();
    this->summons.clear();
}

void Necromancer::display()
{
    cout << "        Necromancer" << endl;
    Character::display();
    cout << "===========[ Summon ]==========" << endl;
    for (auto summon : this->summons) {
        summon->display();
    }
}

void Necromancer::viewCharStats() {
    Character::viewCharStats();
    cout << "================[ UNIQUE STATS ]=================" << endl;
    cout << "Summon Chance      : " << this->summonChance << " %" << endl;
}

void Necromancer::viewCharStats() {
    Character::viewCharStats();
    cout << "================[ UNIQUE STATS ]=================" << endl;
    cout << "Summon Chance      : " << this->summonChance << " %" << endl;
}

void Necromancer::viewCharStats() {
    Character::viewCharStats();
    cout << "================[ UNIQUE STATS ]=================" << endl;
    cout << "Summon Chance      : " << this->summonChance << " %" << endl;
}

Necromancer *Necromancer::clone() const
{
    return new Necromancer(*this);
}