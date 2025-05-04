#include "../../../include/unit/character/CharacterCreator.hpp"
#include "../../../include/config/ConfigExceptions.hpp"

unique_ptr<Character> createCharacterFromFile(const string& filePath) {
    FileReader reader(filePath);

    string name, characterType;
    int level, maxHealth, maxMana, healthRegen, manaRegen, attackDamage, str, dex, intel, exp, mastery, gold, expToLevelUp;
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

            if (!valid) throw ConfigInvalidException(filePath);
            return make_unique<Assassin>(name, level, maxHealth, maxMana, healthRegen, manaRegen, defense, str, dex, intel, skills, exp, mastery, gold, new Inventory(), expToLevelUp, criticalChance, criticalMultiplier);
        } else if (characterType == "Berserker") {
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) throw ConfigInvalidException(filePath);
            return make_unique<Berserker>(name, level, maxHealth, maxMana, healthRegen, manaRegen, defense, str, dex, intel, skills, exp, mastery, gold, new Inventory(), expToLevelUp);
        } else if (characterType == "Fighter") {
            float blockChance;
            valid &= reader.getNextFloat(blockChance);
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) throw ConfigInvalidException(filePath);
            return make_unique<Fighter>(name, level, maxHealth, maxMana, healthRegen, manaRegen, defense, str, dex, intel, skills, exp, mastery, gold, new Inventory(), expToLevelUp, blockChance);
        } else if (characterType == "Mage") {
            int extraMana;
            valid &= reader.getNextInt(extraMana);
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) throw ConfigInvalidException(filePath);
            return make_unique<Mage>(name, level, maxHealth, maxMana, healthRegen, manaRegen, defense, str, dex, intel, skills, exp, mastery, gold, new Inventory(), expToLevelUp, extraMana);
        } else if (characterType == "Necromancer") {
            double summonChance;
            valid &= reader.getNextDouble(summonChance);
            vector<string> skillIds = reader.getNextStringList();
            vector<Skill*> skills;
            for (auto it = skillIds.begin(); it != skillIds.end(); ++it) {
                skills.push_back(SkillRegistry::getSkill(*it).get());
            }

            if (!valid) throw ConfigInvalidException(filePath);
            return make_unique<Necromancer>(name, level, maxHealth, maxMana, healthRegen, manaRegen, defense, str, dex, intel, skills, exp, mastery, gold, new Inventory(), expToLevelUp, vector<Mob*>(), summonChance);
        }
    }
}

void CharacterCreator::saveCharacterToFile(Character& character, const string& filePath) {
    FileWriter writer(filePath);

    writer.writeItem(character.getName());
    writer.writeItem(character.getCharacterType());
    writer.writeInt(character.getLevel());
    writer.writeInt(character.getMaxHealth().getBase());
    writer.writeInt(character.getMaxMana().getBase());
    writer.writeInt(character.getHealthRegen().getBase());
    writer.writeInt(character.getManaRegen().getBase());
    writer.writeInt(character.getattackDamage().getBase());
    writer.writeInt(character.getDefense().getBase());
    writer.writeInt(character.getStats().getStrength().getBase());
    writer.writeInt(character.getStats().getAgility().getBase());
    writer.writeInt(character.getStats().getIntelligence().getBase());
    writer.writeInt(character.getExp());
    writer.writeInt(character.getMastery());
    writer.writeInt(character.getGold());
    writer.writeInt(character.getExpToLevelUp());
    if (character.getCharacterType() == "Assassin") {
        Assassin assassin = dynamic_cast<Assassin&>(character);
        writer.writeFloat(assassin.getCriticalChance());
        writer.writeFloat(assassin.getCriticalMultiplier());
    } else if (character.getCharacterType() == "Fighter") {
        Fighter fighter = dynamic_cast<Fighter&>(character);
        writer.writeInt(fighter.getBlockChance());
    } else if (character.getCharacterType() == "Mage") {
        Mage mage = dynamic_cast<Mage&>(character);
        writer.writeInt(mage.getExtraMana());
    } else {
        Necromancer necromancer = dynamic_cast<Necromancer&>(character);
        writer.writeDouble(necromancer.getSummonChance());
    }

    vector<Skill*> skills = character.getSkills();
    vector<string> skillIds;
    for (auto it = skills.begin(); it != skills.end(); ++it) {
        skillIds.push_back((*it)->getId());
    }
    writer.writeStringList(skillIds);
}