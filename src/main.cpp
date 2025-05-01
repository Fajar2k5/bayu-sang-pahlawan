#include "effect/EffectFactory.hpp"
#include "skill/SkillRegistry.hpp"
#include "skill/SkillTree.hpp"
#include "items/ItemFactory.hpp"
#include "shop/Shop.hpp"
#include "unit/mob/mobfactory.hpp"
#include "unit/character/character.hpp"
#include "unit/character/assassin.hpp"
#include "unit/character/berserker.hpp"
#include "unit/character/fighter.hpp"
#include "unit/character/mage.hpp"
#include "unit/character/necromancer.hpp"
#include "ui/IOHandler.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <limits>
#include <chrono>
#include <iomanip>
#include <thread>
#include "../include/ui/IOHandler.hpp"

using namespace std;

Character* createCharacter() {
    IOHandler::showMessage(IOHandler::newCharacter);
    int characterType = chooseCharacter();
    clearScreen();
    IOHandler::showMessage(IOHandler::newCharacter);
    string name = inputName();
    clearScreen();

    Character* character = nullptr;

    if (characterType == 1) {
        character = new Assassin(
            name, "Assassin", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
            vector<Skill*>(), vector<Effect*>(), 0, 0, 0,
            new Inventory(), 100, 20, 1.5
        );
    } else if (characterType == 2) {
        character = new Berserker(
            name, "Berserker", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
            vector<Skill*>(), vector<Effect*>(), 0, 0, 0,
            new Inventory(), 100
        );
    } else if (characterType == 3) {
        character = new Fighter(
            name, "Fighter", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
            vector<Skill*>(), vector<Effect*>(), 0, 0, 0,
            new Inventory(), 100, 20
        );
    } else if (characterType == 4) {
        character = new Mage(
            name, "Mage", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
            vector<Skill*>(), vector<Effect*>(), 0, 0, 0,
            new Inventory(), 100, 5
        );
    } else if (characterType == 5) {
        character = new Necromancer(
            name, "Necromancer", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
            vector<Skill*>(), vector<Effect*>(), 0, 0, 0,
            new Inventory(), 100, vector<Mob*>(), 50
        );
    }

    bool confirm = IOHandler::characterConfirmation(character);

    while (!confirm) {
        delete character; // cleanup sebelum buat baru
        character = nullptr;

        IOHandler::showMessage(IOHandler::newCharacter);
        characterType = chooseCharacter();
        clearScreen();
        IOHandler::showMessage(IOHandler::newCharacter);
        name = inputName();
        clearScreen();

        if (characterType == 1) {
            character = new Assassin(name, "Assassin", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
                vector<Skill*>(), vector<Effect*>(), 0, 0, 0, new Inventory(), 100, 20, 1.5);
        } else if (characterType == 2) {
            character = new Berserker(name, "Berserker", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
                vector<Skill*>(), vector<Effect*>(), 0, 0, 0, new Inventory(), 100);
        } else if (characterType == 3) {
            character = new Fighter(name, "Fighter", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
                vector<Skill*>(), vector<Effect*>(), 0, 0, 0, new Inventory(), 100, 20);
        } else if (characterType == 4) {
            character = new Mage(name, "Mage", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
                vector<Skill*>(), vector<Effect*>(), 0, 0, 0, new Inventory(), 100, 5);
        } else if (characterType == 5) {
            character = new Necromancer(name, "Necromancer", 1, 100, 40, 5, 2, 0, 30, 10, 10, 10,
                vector<Skill*>(), vector<Effect*>(), 0, 0, 0, new Inventory(), 100, vector<Mob*>(), 50);
        }

        confirm = IOHandler::characterConfirmation(character);
    }

    return character;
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

    IOHandler::showMessage(IOHandler::lore);
    printWelcome();

    clearScreen();
    IOHandler::showMessage(IOHandler::title);

    int command;
    while (true) {
        showMenu();
        cin >> command;
        clearScreen();

        switch (command) {
            case 1: {
                IOHandler::showMessage(IOHandler::lore);
                IOHandler::showMessage(IOHandler::musuh);
                printWelcome();
                if (pressEnterToContinue()) {
                    clearScreen();
                    Character* character = createCharacter();
                    break;
                }
            }
            case 2: {
                IOHandler::showMessage("You have chosen to load a saved game.");
                break;
            }
            case 3: {
                IOHandler::showMessage(IOHandler::exitScreen);
                std::this_thread::sleep_for(std::chrono::seconds(3));
                return 0;
            }
            default: {
                IOHandler::showMessage(IOHandler::title);
                IOHandler::showMessage("Invalid command. Please try again.\n");
                continue;
            }
        }

        std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. Skill", "5. Exit", "6. ???????"};
        int choice = cli_menu::runMenu(options, "Main Menu");
        std::cout << "You chose: " << options[choice] << "\n";

        break; // jika case valid (1/2), keluar loop
    }
    return 0;
}