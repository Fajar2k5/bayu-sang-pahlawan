#include "effect/EffectFactory.hpp"
#include "skill/SkillRegistry.hpp"
#include "skill/SkillTree.hpp"
#include "items/ItemFactory.hpp"
#include "shop/Shop.hpp"
#include "unit/mob/mobfactory.hpp"
#include "unit/character/assassin.hpp"
#include "unit/character/berserker.hpp"
#include "unit/character/fighter.hpp"
#include "unit/character/mage.hpp"
#include "unit/character/necromancer.hpp"
#include "ui/IOHandler.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
using namespace std;

Character* createCharacter() {
    int characterType;
    int characterType = chooseCharacter();
    string name = inputName();
    if (characterType == 1) {
        return new Assassin();
    } else if (characterType == 2) {
        return new Berserker();
    } else if (characterType == 3) {
        return new Fighter();
    } else if (characterType == 4) {
        return new Mage();
    } else if (characterType == 5) {
        return new Necromancer();
    }
    return nullptr;
}

int main() {
    EffectFactory::registerEffectFromFile("data/effects.txt");
    SkillRegistry::registerSkillFromFile("data/skills.txt");
    SkillTree tree = SkillTree::growTreeFromFile("data/tree.txt");
    ItemFactory::registerItemsFromFile("data/items.txt");
    Shop shop;
    shop.loadFromFile("data/shop.txt");
    MobFactory::registerMobsFromFile("data/mobs.txt");

    BasicMob mob = MobFactory::createRandomBasicMob();
    // mob.display();

    clearScreen();
    showMessage(IOHandler::title);

    int command;
    while (true) {
        showMenu();
        cin >> command;
        clearScreen();

        switch (command) {
            case 1:
                showMessage(IOHandler::lore);
                showMessage(IOHandler::musuh);
                printWelcome();
                cin.ignore();
                clearScreen();
                showMessage(IOHandler::newCharacter);
                break;
            case 2:
                showMessage("You have chosen to load a saved game.");
                break;
            case 3:
                showMessage(IOHandler::exitScreen);
                std::this_thread::sleep_for(std::chrono::seconds(3));
                return 0;
            default:
                showMessage(IOHandler::title);
                showMessage("Invalid command. Please try again.\n");
                continue;
        }

        break; // jika case valid (1/2), keluar loop
    }
    return 0;
}