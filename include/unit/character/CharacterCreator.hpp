#ifndef __CharacterCreator__HPP__
#define __CharacterCreator__HPP__

#include "character.hpp"
#include "assassin.hpp"
#include "berserker.hpp"
#include "fighter.hpp"
#include "mage.hpp"
#include "necromancer.hpp"
#include "../../config/FileReader.hpp"
#include "../../skill/SkillRegistry.hpp"

class CharacterCreator {
public:
    static unique_ptr<Character> createCharacterFromFile(const string& filePath);
    static void saveCharacterToFile(Character& character, const string& filePath);
};

#endif