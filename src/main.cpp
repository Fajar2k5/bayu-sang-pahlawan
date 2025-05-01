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
#include "../include/ui/IOHandler.hpp"

using namespace std;

Character* createCharacter() {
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

void lore() {
    cout << "Dunia kini dihantui oleh gate-gate muncul di Ketalen, Fajar sang Pecundang melarikan diri dan tidak mau melindungi kota. Kini tersisa Bayu seorang diri berusaha melindungi warga Rohingya. Bayu harus mencegah terjadinya dungeon break agar kota tidak dipenuhi seisi monster. Oleh karena itu, Bayu harus memasuki satu persatu dungeon yang muncul serta menghabisi seluruh musuh di dalamnya. Kisah bayu sang pahlawan dimulai di sini!" << endl;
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

    lore();
    printWelcome();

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

        std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. Skill", "5. Exit", "6. ???????"};
        int choice = cli_menu::runMenu(options, "Main Menu");
        std::cout << "You chose: " << options[choice] << "\n";

        break; // jika case valid (1/2), keluar loop
    }
    return 0;
}