#include "../../include/unit/character/CharacterCreator.hpp"

unique_ptr<Character> createCharacterFromFile(const string& filePath) {
    FileReader reader(filePath);

    string name, characterType;
    int level, maxHealth, maxMana, healthRegen, manaRegen, healthRegen, manaRegen, attackDamage, str, dex, intel, exp, mastery, gold, expToLevelUp;
    float defense;
    while (true) {
        bool valid = reader.getNextQuotedString(name);
        valid &= reader.getNextItem(characterType);
        valid &= reader.getNextInt(level);
        valid &= reader.getNextInt(maxHealth);
        valid &= reader.getNextInt(maxMana);
        valid &= reader.getNextInt(healthRegen);
        valid &= reader.getNextInt(manaRegen);
        valid &= reader.getNextInt(attackDamage);
        valid &= reader.getNextFloat(defense);
        valid &= reader.getNextInt(str);
        valid &= reader.getNextInt(dex);
        valid &= reader.getNextInt(intel);
        valid &= reader.getNextInt(exp);
        valid &= reader.getNextInt(mastery);
        valid &= reader.getNextInt(gold);
        valid &= reader.getNextInt(expToLevelUp);
        if (characterType == "Assassin") {
            float criticalChance, criticalMultiplier;
            valid &= reader.getNextFloat(criticalChance);
            valid &= reader.getNextFloat(criticalMultiplier);
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) break;
            return make_unique<Assassin>(name, "Character", level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, defense, str, dex, intel, skills, vector<Effect*>(), exp, mastery, gold, new Inventory(), expToLevelUp, criticalChance, criticalMultiplier);
        } else if (characterType == "Berserker") {
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) break;
            return make_unique<Berserker>(name, "Character", level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, defense, str, dex, intel, skills, vector<Effect*>(), exp, mastery, gold, new Inventory(), expToLevelUp);
        } else if (characterType == "Fighter") {
            float blockChance;
            valid &= reader.getNextFloat(blockChance);
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) break;
            return make_unique<Fighter>(name, "Character", level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, defense, str, dex, intel, skills, vector<Effect*>(), exp, mastery, gold, new Inventory(), expToLevelUp, blockChance);
        } else if (characterType == "Mage") {
            int extraMana;
            valid &= reader.getNextInt(extraMana);
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) break;
            return make_unique<Mage>(name, "Character", level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, defense, str, dex, intel, skills, vector<Effect*>(), exp, mastery, gold, new Inventory(), expToLevelUp, extraMana);
        } else if (characterType == "Necromancer") {
            double summonChance;
            valid &= reader.getNextDouble(summonChance);
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) break;
            return make_unique<Necromancer>(name, "Character", level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, defense, str, dex, intel, skills, vector<Effect*>(), exp, mastery, gold, new Inventory(), expToLevelUp, vector<Mob*>(), summonChance);
        }
    }
}