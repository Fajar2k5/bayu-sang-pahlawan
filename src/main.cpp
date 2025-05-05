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
#include "cheat/cheat.hpp" // Apakah Error include cpp
#include "ui/IOHandler.hpp"
#include "../include/unit/character/CharacterCreator.hpp"
#include "../include/dungeon/dungeon.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <limits>
#include <chrono>
#include <iomanip>
#include <thread>
#include <algorithm>
#include <filesystem>
#include "../include/ui/IOHandler.hpp"
#include <queue>

// Locations ID
#define MAIN_MENU 0
#define DUNGEON 1
#define SHOP 2
#define INVENTORY 3
#define SKILL 4
#define CHEAT 5

vector<pair<string,string>> costsV = {
    {to_string(S_MIN_LEVEL), to_string(S_ENTRY_COST)},
    {to_string(A_MIN_LEVEL), to_string(A_ENTRY_COST)},
    {to_string(B_MIN_LEVEL), to_string(B_ENTRY_COST)},
    {to_string(C_MIN_LEVEL), to_string(C_ENTRY_COST)},
    {to_string(D_MIN_LEVEL), to_string(D_ENTRY_COST)},
    {to_string(E_MIN_LEVEL), to_string(E_ENTRY_COST)},
    {to_string(0), to_string(0)}
};

using namespace std;

void printAnimated(const std::string& text, int delayMs = 20) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
    std::cout << std::endl;
}

void printAnimatedBayu(const std::string& text, int delayMs = 100) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::microseconds(delayMs));
    }
    std::cout << std::endl;
}

bool isStringEqual(const std::string& str1, const std::string& str2) {
    if (str1.length() != str2.length()) {
        return false;
    }

    for (size_t i = 0; i < str1.length(); ++i) {
        if (str1[i] != str2[i]) {
            return false;
        }
    }

    return true;
}

void printCheatSuccess() {
    clearScreen();
    printAnimatedBayu(IOHandler::bayuSangPahlawan);
    clearScreen();
    IOHandler::showMessage(IOHandler::berkah);
    printAnimated("Anda telah mengingat perkataan Bayu Sang Pahlawan dengan baik!", 20); cout << std::endl;
}

Character* createCharacter() {
    int characterType;
    string name;
    Character* character = nullptr;
    Inventory* inventory = new Inventory();
    while (true) {
        IOHandler::showMessage(IOHandler::newCharacter);
        characterType = chooseCharacter();
        clearScreen();
        IOHandler::showMessage(IOHandler::newCharacter);
        name = inputName();
        clearScreen();

        if (characterType == 1) {
            character = new Assassin(
                name, 1, 100, 40, 5, 2, 30, 9, 13, 8,
                vector<Skill*>(), 0, 0, 1000, inventory, 100, 20, 1.5
            );
            inventory->setCharacter(character);
            break;
        } else if (characterType == 2) {
            character = new Berserker(
                name,  1, 100, 40, 5, 2, 35, 13, 8, 7,
                vector<Skill*>(), 0, 0, 1000, inventory, 100
            );
            inventory->setCharacter(character);
            break;
        } else if (characterType == 3) {
            character = new Fighter(
                name, 1, 100, 40, 5, 2, 35, 12, 10, 7,
                vector<Skill*>(), 0, 0, 1000, inventory, 100, 20
            );
            inventory->setCharacter(character);
            break;
        } else if (characterType == 4) {
            character = new Mage(
                name, 1, 100, 40, 5, 2, 25, 7, 8, 14,
                    vector<Skill*>(), 0, 0, 1000, inventory, 100, 5
            );
            inventory->setCharacter(character);
            break;
        } else if (characterType == 5) {
            character = new Necromancer(
                name, 1, 100, 40, 5, 2, 25, 7, 7, 14,
                vector<Skill*>(), 0, 0, 1000, inventory, 100, vector<Mob*>(), 50
            );
            inventory->setCharacter(character);
            break;
        } else {
            continue;
        }
    }
    character->addSkill(character->getSkillTree().getRoot()->getSkill().get());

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
            character = new Assassin(name, 1, 100, 40, 5, 2, 30, 9, 13, 8,
                vector<Skill*>(), 0, 0, 1000, inventory, 100, 20, 1.5);
            inventory->setCharacter(character);
        } else if (characterType == 2) {
            character = new Berserker(name,  1, 100, 40, 5, 2, 35, 13, 8, 7,
                vector<Skill*>(), 0, 0, 1000, inventory, 100);
                inventory->setCharacter(character);
        } else if (characterType == 3) {
            character = new Fighter(name, 1, 100, 40, 5, 2, 35, 12, 10, 7,
                vector<Skill*>(), 0, 0, 1000, inventory, 100, 20);
            inventory->setCharacter(character);
        } else if (characterType == 4) {
            character = new Mage(name, 1, 100, 40, 5, 2, 25, 7, 8, 14,
                vector<Skill*>(), 0, 0, 1000, inventory, 100, 5);
            inventory->setCharacter(character);
        } else if (characterType == 5) {
            character = new Necromancer(name, 1, 100, 40, 5, 2, 25, 7, 7, 14,
                vector<Skill*>(), 0, 0, 1000, inventory, 100, vector<Mob*>(), 50);
            inventory->setCharacter(character);
        }

        confirm = IOHandler::characterConfirmation(character);
    }

    return character;
}

int main() {
    int location;
    int dungGoldReward;
    int dungExpReward;
    int dungGoldPenalty;
    int dungExpPenalty;
    int dungEntryCost;
    int dungMinPlayerLvl;
    string dungRank;
    EffectFactory::registerEffectFromFile("data/effects.txt");
    SkillRegistry::registerSkillFromFile("data/skills.txt");
    ItemFactory::registerItemsFromFile("data/items.txt");
    Assassin::skillTree = SkillTree::growTreeFromFile("data/tree.txt");
    Berserker::skillTree = SkillTree::growTreeFromFile("data/tree.txt");
    Fighter::skillTree = SkillTree::growTreeFromFile("data/tree.txt");
    Mage::skillTree = SkillTree::growTreeFromFile("data/tree.txt");
    Necromancer::skillTree = SkillTree::growTreeFromFile("data/tree.txt");
    Shop shop;
    MobFactory::registerMobsFromFile("data/mobs.txt");
    MobFactory::registerMobLootsFromFile("data/mobloot.txt");

    BasicMob mob = MobFactory::createRandomBasicMob();
    // mob.display();

    queue<Unit*> player = {};
    std::vector<std::string> dungeonOptions = {"1. Enter Dungeon", "2. Return"};
    int dungeonChoice;

    // IOHandler::showMessage(IOHandler::lore);
    // IOHandler::showMessage(IOHandler::musuh);
    // std::cout << "\nPress Enter to continue...";
    // pressEnterToContinue();
    printWelcome();

    clearScreen();
    IOHandler::showMessage(IOHandler::title);

    string command;
    Character* character = nullptr;
    int choice;

    while (true) {
        while (character==nullptr) {
            
        showMenu();
        cin >> command;
        clearScreen();

        if (command != "1" && command != "2" && command != "3") {
            IOHandler::showMessage(IOHandler::title);
            IOHandler::showMessage("Invalid command. Please try again.\n");
            continue;
        }

        switch (stoi(command)) {
            case 1: {
                printAnimated(IOHandler::lore, 1);
                std::this_thread::sleep_for(std::chrono::seconds(3));
                IOHandler::showMessage(IOHandler::musuh); cout << std::endl;
                cout << "> Press Enter to continue" << endl;
                if (pressEnterToContinue()) clearScreen();
                printWelcome();
                if (pressEnterToContinue1()) {
                    clearScreen();
                    character = createCharacter();
                    shop.loadFromFile("data/shop.txt");
                    // for (int i = 0; i < 100; i++) {
                    //     character->levelUp();
                    // }
                    player.push(character);
                    // character->addGold(100000);
                    try {if (player.empty()) throw std::runtime_error("Player queue is empty.");
                    if (player.front() == nullptr) throw std::runtime_error("Player character is null.");}
                    catch (const exception& e) {
                        IOHandler::showMessage(std::string("Failed to load player: \nRetry..") + e.what());
                    }
                }
                break;
            }
            case 2: {
                IOHandler::showMessage("You have chosen to load a saved game.");

                // Buka dialog untuk pilih folder
                string folderPath = "data/";
                string folderName;
                cout << "Enter the folder name to load: ";
                cin >> folderName;
                folderPath += folderName;
                    std::string equipmentFilePath = std::string(folderPath) + "/equipment.txt";
                    std::string backpackFilePath = std::string(folderPath) + "/backpack.txt";
                    std::string characterFilePath = std::string(folderPath) + "/character.txt";
                    std::string shopFilePath = std::string(folderPath) + "/shop.txt";
                    try{
                        character = CharacterCreator::createCharacterFromFile(characterFilePath).release();
                        character->display();
                        if (character == nullptr) {
                            throw std::runtime_error("Failed to create character from file.");
                        }
                    } catch (const exception& e) {
                        IOHandler::showMessage(std::string("Failed to load character: ") + e.what());
                    }

                    try {
                        if (character == nullptr) {
                            throw std::runtime_error("Failed to load equipment from file.");
                        }
                        character->getInventory().setCharacter(character);
                        character->getInventory().loadEquipmentFromFile(equipmentFilePath);
                        IOHandler::showMessage("Equipment successfully loaded!");
                    } catch (const exception& e) {
                        IOHandler::showMessage(std::string("Failed to load equipment: ") + e.what());
                    }

                    try {
                        if (character == nullptr) {
                            throw std::runtime_error("Failed to load equipment from file.");
                        }
                        character->getInventory().loadBackpackFromFile(backpackFilePath);
                        IOHandler::showMessage("Backpack successfully loaded!");
                    } catch (const exception& e) {
                        IOHandler::showMessage(std::string("Failed to load backpack: ") + e.what());
                    }

                    try {
                        shop.loadFromFile(shopFilePath);
                        IOHandler::showMessage("Shop successfully loaded!");
                    } catch (const exception& e) {
                        IOHandler::showMessage(std::string("Failed to load shop: ") + e.what());
                    }

                    try {player.push(character);
                    if (player.empty()) throw std::runtime_error("Player queue is empty.");
                    if (player.front() == nullptr) throw std::runtime_error("Player character is null.");}
                    catch (const exception& e) {
                        IOHandler::showMessage(std::string("Failed to load player: \nRetry..") + e.what());
                    }

                break;
            }
            case 3: {
                IOHandler::showMessage(IOHandler::exitScreen);
                std::this_thread::sleep_for(std::chrono::seconds(3));
                return 0;
            }
        }
    }


        // std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. Skill", "5. Save", "6. Exit", "7. Misterious"};
        // choice = cli_menu::runMenu(options, "Main Menu");
        // std::cout << "You chose: " << options[choice] << "\n";
        while (true) {
            // player.front()->heal(10000);
            IOHandler::showMessage(IOHandler::title);
            std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. View Character", "5. Skill", "6. Save", "7. Misterious", "8. Exit"};
            choice = cli_menu::runMenu(options, "Main Menu", IOHandler::title);
        if (choice == 7) {
            IOHandler::showMessage(IOHandler::exitScreen);
            std::this_thread::sleep_for(std::chrono::seconds(3));
            return 0;
        }
        else if (choice == 3) {
            clearScreen();
            IOHandler::showMessage(IOHandler::character);
            if (isStringEqual(character->getCharacterType(), "Assassin")) {
                IOHandler::showMessage(IOHandler::assassin);
            } else if (isStringEqual(character->getCharacterType(), "Berserker")) {
                IOHandler::showMessage(IOHandler::berserker);
            } else if (isStringEqual(character->getCharacterType(), "Fighter")) {
                IOHandler::showMessage(IOHandler::fighter);
            } else if (isStringEqual(character->getCharacterType(), "Mage")) {
                IOHandler::showMessage(IOHandler::mage);
            } else if (isStringEqual(character->getCharacterType(), "Necromancer")) {
                IOHandler::showMessage(IOHandler::necromancer);
            }
            cout << "══════════════════════════════════════════════════════════════════════════" << endl;
            character->viewCharStats();
            // cout << "══════════════════════════════════════════════════════════════════════════" << endl;
            character->getInventory().displayEquipment();
            cout << "══════════════════════════════════════════════════════════════════════════" << endl;
            // BasicMob a = MobFactory::createRandomBasicMob();
            // a.viewCharStats();
            cout << "> Press Enter to Back" << endl;
            if (pressEnterToContinue1()) {
                clearScreen();
                IOHandler::showMessage(IOHandler::title);
                std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. View Character", "5. Skill", "6. Save", "7. Misterious", "8. Exit"};
            }

        }
        else if (choice == 6)
        {
            IOHandler::showMessage(IOHandler::berkah);
            string code = "apalah";
            vector<string> cheatOptions = {"ADD_GOLD", "HESOYAM", "BAYUSANGPAHLAWAN", "NO_GOD_MODE", "ADD_EXP"};
            while (!isStringEqual(code, "back")) {
                std::string code = inputCodeCheat();
                if (isStringEqual(code, "back")) {
                    clearScreen();
                    IOHandler::showMessage(IOHandler::title);
                    std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. View Character", "5. Skill", "6. Save", "7. Misterious", "8. Exit"};
                    choice = cli_menu::runMenu(options, "Main Menu");
                    break;
                }
                for (int i=0; i<cheatOptions.size(); i++) {
                    if (isStringEqual(code, cheatOptions.at(i))) {
                        cheatOutCombat(*dynamic_cast<Character*>(player.front()), code);
                        printCheatSuccess();
                        if (isStringEqual(code, "ADD_GOLD")) {
                            std::cout << "Added 1000 gold to player.\n";
                        } else if (isStringEqual(code, "HESOYAM")) {

                        } else if (isStringEqual(code, "BAYUSANGPAHLAWAN")) {
                            std::cout << "God mode activated for player.\n";
                        } else if (isStringEqual(code, "NO_GOD_MODE")){
                            std::cout << "God mode deactivated for player.\n";
                        } else {
                            std::cout << "Exp Obtained : 1000\n";
                        }
                        break;
                    }
                    clearScreen();
                    IOHandler::showMessage("Perkataan yang Anda masukkan salah!");
                    cout << code; cout << " : \"Bayu Sang Pahlawan Tidak Pernah Mengatakan Hal Seperti Itu\"" << endl;
                }
            }
        } else if (choice == 0) {
                cout << IOHandler::dungeonBanner << endl;
                dungeonChoice = cli_menu::runMenu(dungeonOptions, "Main Menu", IOHandler::dungeonBanner);
                std::cout << "You chose: " << dungeonOptions[dungeonChoice] << "\n";
                if (dungeonChoice == 0) {
                    // Enter Dungeon
                    cout << "Entering dungeon..." << endl;
                    options = {"1. Rank S", "2. Rank A", "3. Rank B", "4. Rank C", "5. Rank D", "6. Rank E", "7. Special Dungeon", "8. Return"};
                    choice = cli_menu::runDungeonRankMenu(options, costsV);
                    if (choice == 0) {
                        location = DUNGEON;
                        dungRank = "S";
                        dungGoldReward = S_GOLD_REWARD;
                        dungExpReward = S_EXP_REWARD;
                        dungGoldPenalty = S_GOLD_PENALTY;
                        dungExpPenalty = S_EXP_PENALTY;
                        dungEntryCost = S_ENTRY_COST;
                        dungMinPlayerLvl = S_MIN_LEVEL;
                        // Enter S Rank Dungeon
                    } else if (choice == 1) {
                        location = DUNGEON;
                        dungRank = "A";
                        dungGoldReward = A_GOLD_REWARD;
                        dungExpReward = A_EXP_REWARD;
                        dungGoldPenalty = A_GOLD_PENALTY;
                        dungExpPenalty = A_EXP_PENALTY;
                        dungEntryCost = A_ENTRY_COST;
                        dungMinPlayerLvl = A_MIN_LEVEL;
                        // Enter A Rank Dungeon
                    } else if (choice == 2) {
                        location = DUNGEON;
                        dungRank = "B";
                        dungGoldReward = B_GOLD_REWARD;
                        dungExpReward = B_EXP_REWARD;
                        dungGoldPenalty = B_GOLD_PENALTY;
                        dungExpPenalty = B_EXP_PENALTY;
                        dungEntryCost = B_ENTRY_COST;
                        dungMinPlayerLvl = B_MIN_LEVEL;
                        // Enter B Rank Dungeon
                    } else if (choice == 3) {
                        location = DUNGEON;
                        dungRank = "C";
                        dungGoldReward = C_GOLD_REWARD;
                        dungExpReward = C_EXP_REWARD;
                        dungGoldPenalty = C_GOLD_PENALTY;
                        dungExpPenalty = C_EXP_PENALTY;
                        dungEntryCost = C_ENTRY_COST;
                        dungMinPlayerLvl = C_MIN_LEVEL;
                        // Enter C Rank Dungeon
                    } else if (choice == 4) {
                        location = DUNGEON;
                        dungRank = "D";
                        dungGoldReward = D_GOLD_REWARD;
                        dungExpReward = D_EXP_REWARD;
                        dungGoldPenalty = D_GOLD_PENALTY;
                        dungExpPenalty = D_EXP_PENALTY;
                        dungEntryCost = D_ENTRY_COST;
                        dungMinPlayerLvl = D_MIN_LEVEL;
                        // Enter D Rank Dungeon
                    } else if (choice == 5) {
                        location = DUNGEON;
                        dungRank = "E";
                        dungGoldReward = E_GOLD_REWARD;
                        dungExpReward = E_EXP_REWARD;
                        dungGoldPenalty = E_GOLD_PENALTY;
                        dungExpPenalty = E_EXP_PENALTY;
                        dungEntryCost = E_ENTRY_COST;
                        dungMinPlayerLvl = E_MIN_LEVEL;
                        // Enter E Rank Dungeon
                    } else if (choice == 6) {
                        location = DUNGEON;
                        dungRank = "Special";
                        dungGoldReward = SPECIAL_GOLD_REWARD;
                        dungExpReward = SPECIAL_EXP_REWARD;
                        dungGoldPenalty = SPECIAL_GOLD_PENALTY;
                        dungExpPenalty = SPECIAL_EXP_PENALTY;
                        dungEntryCost = 0;
                        dungMinPlayerLvl = 0;
                        // Enter Special Dungeon
                    } else if (choice == 7) {
                        break;
                    }
                    
                } else if (dungeonChoice == 1) {
                    // Return
                }
                // break;
            }
            else if (choice == 1) {
                while (true) {
            std::vector<std::string> options = {"Weapon", "Armor", "Potion", "Pendant", "Sell Item", "Return"};
             int choice = cli_menu::runMenu(options, "Shop",IOHandler::shopBanner);
            if (choice == 0) {
                std::cout<<IOHandler::shopBanner << endl;
                shop.display("Weapon");
                try {
                    int totalItems = shop.getWeaponStocks().size();
                    std::cout << "Pilih nomor item yang ingin dibeli (atau back untuk kembali): \n";
                    string index, itemID,amount,rarity;
                    cin >> index;
                    if (index == "back") {
                        break;
                    }
                    int indexInt = std::stoi(index);
                    indexInt--;
                    if (indexInt < 0 || indexInt >= totalItems) {
                        throw ShopException("Invalid item index.");
                    }
                    auto weaponStocks = shop.getWeaponStocks();
                    if (indexInt >= 0 && indexInt < weaponStocks.size()) {
                        auto it = weaponStocks.begin();
                        std::advance(it, indexInt);
                        itemID = it->first->getId();
                        rarity = it->first->getRarity();
                    } else {
                        throw ShopException("Invalid item index.");
                    }
                    std::cout << "Masukkan jumlah yang ingin dibeli: \n";
                    cin >> amount;
                    int amountInt = std::stoi(amount);
                    shop.buyItem(*character, itemID, rarity, character->getInventory(), amountInt);
                } catch (const ShopException& e) {
                    std::cout << e.what() << std::endl;
                } catch (const std::invalid_argument& e) {
                    std::cout << "Invalid input. Please enter a valid number.\n";
                } catch (const std::out_of_range& e) {
                    std::cout << "Input out of range. Please enter a valid number.\n";
                }
                
                character->getInventory().displayBackpack();
                pressEnterToContinue();
            } else if (choice == 1) {
                std::cout<<IOHandler::shopBanner << endl;
                shop.display("Armor");
                int totalItems = shop.getArmorStocks().size();
                std::cout << "Pilih nomor item yang ingin dibeli (atau back untuk kemabli): \n";
                string index, itemID,amount,rarity;
                try {
                    cin >> index;
                    if (index == "back") {
                        break;
                    }
                    int indexInt = std::stoi(index);
                    indexInt--;
                    if (indexInt < 0 || indexInt >= totalItems) {
                        throw ShopException("Invalid item index.");
                    }
                    auto armorStock = shop.getArmorStocks();
                    if (indexInt >= 0 && indexInt < armorStock.size()) {
                        auto it = armorStock.begin();
                        std::advance(it, indexInt);
                        itemID = it->first->getId();
                        rarity = it->first->getRarity();
                    } else {
                        throw ShopException("Invalid item index.");
                    }
                    std::cout << "Masukkan jumlah yang ingin dibeli: \n";
                    cin >> amount;
                    int amountInt = std::stoi(amount);
                    shop.buyItem(*character, itemID, rarity, character->getInventory(), amountInt);
                } catch (const ShopException& e) {
                    std::cout << e.what() << std::endl;
                } catch (const std::invalid_argument& e) {
                    std::cout << "Invalid input. Please enter a valid number.\n";
                } catch (const std::out_of_range& e) {
                    std::cout << "Input out of range. Please enter a valid number.\n";
                }
                
                character->getInventory().displayBackpack();
                pressEnterToContinue();
            } else if (choice == 2) {
                std::cout<<IOHandler::shopBanner << endl;
                shop.display("Potion");
                try {
                    int totalItems = shop.getPotionStocks().size();
                    std::cout << "Pilih nomor item yang ingin dibeli (atau back untuk kembali): \n";
                    string index, itemID,amount,rarity;
                    cin >> index;
                    if (index == "back") {
                        break;
                    }
                    int indexInt = std::stoi(index);
                    indexInt--;
                    if (indexInt < 0 || indexInt >= totalItems) {
                        throw ShopException("Invalid item index.");
                    }
                    auto potionStock = shop.getPotionStocks();
                    if (indexInt >= 0 && indexInt < potionStock.size()) {
                        auto it = potionStock.begin();
                        std::advance(it, indexInt);
                        itemID = it->first->getId();
                        rarity = it->first->getRarity();
                    } else {
                        throw ShopException("Invalid item index.");
                    }
                    std::cout << "Masukkan jumlah yang ingin dibeli: \n";
                    cin >> amount;
                    int amountInt = std::stoi(amount);
                    shop.buyItem(*character, itemID, rarity, character->getInventory(), amountInt);
                } catch (const ShopException& e) {
                    std::cout << e.what() << std::endl;
                } catch (const std::invalid_argument& e) {
                    std::cout << "Invalid input. Please enter a valid number.\n";
                } catch (const std::out_of_range& e) {
                    std::cout << "Input out of range. Please enter a valid number.\n";
                }
                
                character->getInventory().displayBackpack();
                pressEnterToContinue();
            } else if (choice == 3) {
                std::cout<<IOHandler::shopBanner << endl;
                shop.display("Pendant");
                try {
                    int totalItems = shop.getPendantStocks().size();
                    std::cout << "Pilih nomor item yang ingin dibeli (atau back untuk kembali): \n";
                    string index, itemID,amount,rarity;
                    cin >> index;
                    if (index == "back") {
                        break;
                    }
                    int indexInt = std::stoi(index);
                    indexInt--;
                    if (indexInt < 0 || indexInt >= totalItems) {
                        throw ShopException("Invalid item index.");
                    }
                    auto pendantStock = shop.getPendantStocks();
                    if (indexInt >= 0 && indexInt < pendantStock.size()) {
                        auto it = pendantStock.begin();
                        std::advance(it, indexInt);
                        itemID = it->first->getId();
                        rarity = it->first->getRarity();
                    } else {
                        throw ShopException("Invalid item index.");
                    }
                    std::cout << "Masukkan jumlah yang ingin dibeli: \n";
                    cin >> amount;
                    int amountInt = std::stoi(amount);
                    shop.buyItem(*character, itemID, rarity, character->getInventory(), amountInt);
                } catch (const ShopException& e) {
                    std::cout << e.what() << std::endl;
                } catch (const std::invalid_argument& e) {
                    std::cout << "Invalid input. Please enter a valid number.\n";
                } catch (const std::out_of_range& e) {
                    std::cout << "Input out of range. Please enter a valid number.\n";
                }
                
                character->getInventory().displayBackpack();
                pressEnterToContinue();
            } else if (choice == 4) {
                std::cout<<IOHandler::shopBanner << endl;
                character->getInventory().displayBackpack();
                std::cout << "Enter the item ID of the item you want to sell (atau back untuk kembali): \n";
                string itemID, amount;
                try {
                    cin >> itemID;
                    if (itemID == "back") {
                        break;
                    }
                    std::cout << "Enter the amount of the item you want to sell: \n";
                    cin >> amount;
                    if (amount == "back") {
                        break;
                    }
                    int amountInt = std::stoi(amount);
                    shop.sellItem(*character, itemID, character->getInventory(), amountInt);
                } catch (const ShopException& e) {
                    std::cout << e.what() << std::endl;
                } catch (const std::invalid_argument& e) {
                    std::cout << "Invalid input. Please enter a valid number.\n";
                } catch (const std::out_of_range& e) {
                    std::cout << "Input out of range. Please enter a valid number.\n";
                }
                std::cout << "Item sold successfully!\n";
                character->getInventory().displayBackpack();
                pressEnterToContinue();
            } else if (choice == 5) {
                break;
            } else {
                std::cout << "Invalid choice. Please try again.\n";
            }
        }
            }
            else if (choice == 2) {
                while (true) {
                std::vector<std::string> options = {"Description", "Equip", "Remove", "Move" ,"Back"};
                int choice = cli_menu::runMenu(options, "Inventory",IOHandler::inventoryBanner);
                if (choice == 0) {
                    std::cout<<IOHandler::inventoryBanner << endl;
                    character->getInventory().displayBackpack();
                    try {
                        std::cout << "Enter row and column of the item you want to see (or type 'back' to return): ";
                        std::string row, col;
                        std::cin >> row;
                        if (row == "back") {
                            break;
                        }
                        
                        int rowInt = std::stoi(row);
                        std::cin >> col;
                        if (col == "back") {
                            break;
                        }
                        int colInt = std::stoi(col);
                        if (rowInt < 0 || rowInt >= 4 || colInt < 0 || colInt >= 8) {
                            throw InventoryException("Invalid row or column index.");
                        }
                
                        Item* item = character->getInventory().getItemFromRowCol(rowInt, colInt);
                        if (item) {
                            character->getInventory().getItemInfo(item->getId());
                            pressEnterToContinue();
                            pressEnterToContinue();
                        } else {
                            throw InvalidItemException("No item found at that position.");
                        } 
                    } catch (const std::invalid_argument&) {
                        std::cout << "Invalid input. Please enter numeric row and column.\n";
                    } catch (const InventoryException& e) {
                        std::cout << e.what() << std::endl;
                    } 
                    
                } else if (choice == 1) {
                    std::cout<<IOHandler::inventoryBanner << endl;
                    character->getInventory().displayBackpack();
                    try {
                        std::cout << "Enter row and column of the item you want to equip (or type 'back' to return): ";
                        std::string row, col;
                        std::cin >> row;
                        if (row == "back") {
                            break;
                        }
                        
                        int rowInt = std::stoi(row);
                        std::cin >> col;
                        if (col == "back") {
                            break;
                        }
                        int colInt = std::stoi(col);
                        if (rowInt < 0 || rowInt >= 4 || colInt < 0 || colInt >= 8) {
                            throw InventoryException("Invalid row or column index.");
                        }
                        Item* item = character->getInventory().getItemFromRowCol(rowInt, colInt);
                        if (item) {
                            character->getInventory().equip(item);
                            std::cout << "Item equipped successfully!\n";
                            character->getInventory().displayEquipment();
                            pressEnterToContinue();
                            pressEnterToContinue();
                        } else {
                            throw InventoryException("No item found at that position.");
                        }
                    } catch (const std::invalid_argument&) {
                        std::cout << "Invalid input. Please enter numeric row and column.\n";
                    } catch (const InventoryException& e) {
                        std::cout << e.what() << std::endl;
                    } 
                } else if (choice == 2) {
                    std::cout<<IOHandler::inventoryBanner << endl;
                    character->getInventory().displayEquipment();
                    std::cout << "Enter the type of item you want to remove (Weapon, Helmet, Chestplate, Leggings, Pendant) or type 'back' to return: ";
                    try {
                        std::string itemType;
                        std::cin >> itemType;
                        if (itemType != "Weapon" && itemType != "Helmet" && itemType != "Chestplate" &&
                            itemType != "Leggings" && itemType != "Pendant" && itemType != "back") {
                            throw InventoryException("Invalid Type.");
                        }
                        if (itemType == "back") break;
                        Item* item = character->getInventory().getUnequippedItemFromEquipment(itemType);
                        if (item) {
                            character->getInventory().unequip(item);
                            std::cout << "Item removed successfully!\n";
                            character->getInventory().displayEquipment();
                        } else {
                            throw InventoryException("Invalid Type.");
                        }
                    } catch (const InventoryException& e) {
                        std::cout << e.what() << std::endl;
                    } catch (const std::invalid_argument&) {
                        std::cout << "Invalid input. Please enter a valid item type.\n";
                    }
                    pressEnterToContinue();
                } else if (choice == 3) {
                    std::cout<<IOHandler::inventoryBanner << endl;
                    character->getInventory().displayBackpack();
                    try {
                        std::cout << "Enter row and column of the item you want to move (or type 'back' to return): ";
                        std::string row, col;
                        std::cin >> row;
                        if (row == "back") {
                            break;
                        }
                        
                        int rowInt = std::stoi(row);
                        std::cin >> col;
                        if (col == "back") {
                            break;
                        }
                        int colInt = std::stoi(col);
                        if (rowInt < 0 || rowInt >= 4 || colInt < 0 || colInt >= 8) {
                            throw InventoryException("Invalid row or column index.");
                        }
                        Item* item = character->getInventory().getItemFromRowCol(rowInt, colInt);
                        if (item) {
                            std::cout << "Enter new row and column to move the item: ";
                            cin>> row >> col;
                            int newRow = std::stoi(row);
                            int newCol = std::stoi(col);
                            if (newRow < 0 || newRow >= 4 || newCol < 0 || newCol >= 8) {
                                throw InventoryException("Invalid row or column index.");
                            }
                            Item * existingItem = character->getInventory().getItemFromRowCol(newRow, newCol);
                            if (existingItem != nullptr) {
                                throw InventoryException("Target position is already occupied.");
                            }
                            int amount = character->getInventory().getItemAmount(rowInt, colInt);
                            character->getInventory().setInventoryElement(newRow, newCol, item, amount);
                            character->getInventory().remove(item, amount);
                            character->getInventory().displayBackpack();
                        } else {
                            throw InventoryException("No item found at that position.");
                        }
                    } catch (const std::invalid_argument&) {
                        std::cout << "Invalid input. Please enter numeric row and column.\n";
                    } catch (const InventoryException& e) {
                        std::cout << e.what() << std::endl;
                    }
                    pressEnterToContinue();
                } else if (choice == 4) {
                    break;

                } else {
                    std::cout << "Invalid choice. Please try again.\n";
                }
                // pressEnterToContinue();
            }
         
            }
            else if (choice == 4) {
                while (true) {
                    std::vector<std::string> options = {"View Skill Tree", "View Skill", "Learn Skill", "Back"};
                    int choice = cli_menu::runMenu(options, "Skill",IOHandler::skillBanner);
                    if (choice == 0) {
                        std::cout<<IOHandler::skillBanner << endl;
                        cout << endl;
                        character->getSkillTree().display();
                        cout << endl << "Your skills: ";
                        vector<Skill*> ownedSkills = character->getSkills();
                        if (ownedSkills.size() == 0) {
                            cout << "None" << endl;
                        } else {
                            cout << ownedSkills[0]->getId();
                        }
                        for (auto it = ownedSkills.begin() + 1; it != ownedSkills.end(); ++it) {
                            cout << ", " << (*it)->getId();
                        }
                        cout << endl;
                        cout << endl << "> Press Enter to continue" << endl;
                        if (pressEnterToContinue()) {
                            clearScreen();
                        }
                    } else if (choice == 1) {
                        std::cout<<IOHandler::skillBanner << endl;
                        vector<pair<string, string>> allSkills = SkillRegistry::getAllSkills();
                        sort(allSkills.begin(), allSkills.end(),
                            [](const pair<string, string>& a, const pair<string, string>& b) {
                                return a.second < b.second;
                            });
                        vector<string> skillNames;
                        for (auto it = allSkills.begin(); it != allSkills.end(); ++it) {
                            skillNames.push_back(it->second);
                        }
                        skillNames.push_back("Back");
                        while (true) {
                            int skillChoice = cli_menu::runMenu(skillNames, "View Skills");
                            if (skillChoice == skillNames.size() - 1) {
                                break;
                            } else {
                                SkillRegistry::getSkill(allSkills[skillChoice].first)->display();
                                cout << endl << "> Press Enter to continue" << endl;
                                if (pressEnterToContinue()) {
                                    clearScreen();
                                }
                            }
                        }
                    } else if (choice == 2) {
                        std::cout<<IOHandler::skillBanner << endl;
                        cout << endl;
                        character->getSkillTree().display();
                        cout << endl << "Your skills: ";
                        vector<Skill*> ownedSkills = character->getSkills();
                        if (ownedSkills.size() == 0) {
                            cout << "None" << endl;
                        } else {
                            cout << ownedSkills[0]->getId();
                        }
                        for (auto it = ownedSkills.begin() + 1; it != ownedSkills.end(); ++it) {
                            cout << ", " << (*it)->getId();
                        }
                        cout << endl;
                        vector<Skill*> learnableSkills = character->getSkillTree().findLearnable(ownedSkills);
                        vector<string> skillChoices;
                        for (auto it = learnableSkills.begin(); it != learnableSkills.end(); ++it) {
                            skillChoices.push_back((*it)->getName() + " (" + to_string((*it)->getMasteryCost()) + ")");
                        }
                        skillChoices.push_back("Back");
                        while (true) {
                            int skillChoice = cli_menu::runMenu(skillChoices, "Learn Skill", "Your Mastery: " + to_string(character->getMastery()));
                            if (skillChoice == skillChoices.size() - 1) {
                                break;
                            } else {
                                Skill* newSkill = learnableSkills[skillChoice];
                                if (character->getMastery() < newSkill->getMasteryCost()) {
                                    cout << "You do not have enough mastery to learn this skill." << endl;
                                } else {
                                    character->addSkill(newSkill);
                                    character->addMastery(-newSkill->getMasteryCost());
                                    cout << "You have learned " << newSkill->getName() << endl;
                                    Skill* parentSkill = character->getSkillTree().findNodeWithSkill(newSkill->getId())->getParent()->getSkill().get();
                                    if (character->getSkillTree().isForgettable(parentSkill, character->getSkills())) {
                                        character->removeSkill(parentSkill);
                                        cout << "You have also forgotten " << parentSkill->getName() << endl;
                                    }
                                }
                                cout << endl << "> Press Enter to continue" << endl;
                                if (pressEnterToContinue()) {
                                    clearScreen();
                                }
                            }
                        }
                    } else if (choice == 3) {
                        break;
                    }
                }
            }
            else if (choice == 5) {
                std::cout<<IOHandler::saveBanner << endl;
                string saveFilePath= "data/";
                cout << "Enter folder name (or type back if you want to return): ";
                string folderName;
                cin >> folderName;
                if (folderName == "back") {
                    break;
                }
                saveFilePath += folderName ;
                string characterSave = saveFilePath + "/character.txt";
                string backpackSave = saveFilePath + "/backpack.txt";
                string equipmentSave = saveFilePath + "/equipment.txt";
                string shopSave = saveFilePath + "/shop.txt";
                if (filesystem::exists(saveFilePath) && filesystem::is_directory(saveFilePath)) {
                    if (std::filesystem::exists(characterSave) && std::filesystem::is_regular_file(characterSave)) {
                        std::filesystem::remove(characterSave);
                    }
                    if (std::filesystem::exists(backpackSave) && std::filesystem::is_regular_file(backpackSave)) {
                        std::filesystem::remove(backpackSave);
                    }
                    if (std::filesystem::exists(equipmentSave) && std::filesystem::is_regular_file(equipmentSave)) {
                        std::filesystem::remove(equipmentSave);
                    }
                    if (std::filesystem::exists(shopSave) && std::filesystem::is_regular_file(shopSave)) {
                        std::filesystem::remove(shopSave);
                    }
                } else if (filesystem::exists(saveFilePath) && !filesystem::is_directory(saveFilePath)) {
                    cli_menu::runBattleMenu(cli_menu::okayStringV, "That is already a file.", player.front());
                    break;
                } else {
                    std::filesystem::create_directory(saveFilePath);
                }
                cout << "Saving..." << endl;
                CharacterCreator::saveCharacterToFile(*character, characterSave);
                character->getInventory().saveBackpackToFile(backpackSave);
                character->getInventory().saveEquipmentToFile(equipmentSave);
                shop.saveToFile(shopSave);
            }
            else {
                // cli_menu::err_msg = "Invalid choice. Please try again.";
                cli_menu::runBattleMenu(cli_menu::okayStringV, "Invalid choice. Please try again.", player.front());
            }
                
            while (location == DUNGEON) {
                
                if (player.front()->getLevel() < dungMinPlayerLvl) {
                    // cli_menu::err_msg = ;
                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You are not strong enough\nto enter this dungeon.", player.front());
                    break;
                }
                Character* character = dynamic_cast<Character*>(player.front());
                if (!character) {
                    throw DungeonLogicException("Failed to cast player to character.");
                    break;
                }
                if (character->getGold() < dungEntryCost) {
                    // cli_menu::err_msg = ;
                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You do not have enough gold to enter this dungeon.", player.front());
                    break;
                }
                Dungeon* dung = new Dungeon(dungRank, dungGoldReward, dungExpReward,
                dungGoldPenalty, dungExpPenalty, player);

                character->removeGold(dungEntryCost);
                // cli_menu::err_msg = "Gold deducted: " + std::to_string(dungEntryCost) + ". You are entering the dungeon";
                cli_menu::runBattleMenu(cli_menu::okayStringV, "Gold deducted: " + std::to_string(dungEntryCost) + ". You are entering the dungeon", player.front());
                int action;
                // Add null checks
                while (!(dung->checkDungeonFinished() || dung->checkLose())) {
                    bool ranAway = false;
                    cout << "test;;;;";

                    Chamber* currentChamber = dung->getCurrentChamber();
                    if (!currentChamber) {
                        std::cout << "Error: Current chamber is null!" << std::endl;
                        throw DungeonLogicException("Current chamber is null.");
                    }
                    cout << "Benar" << endl;
                    
                    while (!(currentChamber->checkBattleStatus()) && dung->getChamberLeft() > 0) {

                        if (currentChamber->getCurrentActiveUnit()->effectsHasFlag("stun") || currentChamber->getCurrentActiveUnit()->effectsHasFlag("invisible")) {
                            cli_menu::runBattleMenu(cli_menu::okayStringV, currentChamber->getCurrentActiveUnit()->getName() + " is stunned" + ",\nTurn Skipped", dung->getCurrentChamber()->getCurrentActiveUnit());
                            currentChamber->nextTurn();
                        }
                        cout << "LAnjut";
                        if (dung->getCurrentChamber()->getCurrentTurn() == PLAYER_TURN) {
                            Unit* ally = dung->getCurrentChamber()->getCurrentActiveUnit();
                            cli_menu::runBattleMenu(cli_menu::okayStringV, dung->getCurrentChamber()->getBattle()->getAllyTurns().front()->getName() + "'s Turn", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                            action = cli_menu::runBattleMenu(cli_menu::battleOptions, dung->getCurrentChamber()->getBattle()->getAllyTurns().front()->getName(), ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                            if (action == 0) {
                                // Attack
                                if (dung->getCurrentChamber()->getCurrentActiveUnit()->effectsHasFlag("disarmed")) {
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You can't attack because\nYour are disarmed", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    break;
                                }
                                vector<string> enemiesV;
                                vector<Unit*> enemiesPointerV;
                                queue<Unit*> enemiesQ = dung->getCurrentChamber()->getEnemies();
                                while (!enemiesQ.empty()) {
                                    enemiesV.push_back(enemiesQ.front()->getName());
                                    enemiesPointerV.push_back(enemiesQ.front());
                                    enemiesQ.pop();
                                }
                                enemiesV.push_back("Cancel");
                                int enemyNum = cli_menu::runBattleMenu(enemiesV, "Choose Enemy to Attack", ally, enemiesPointerV, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                if (enemyNum == enemiesV.size() - 1) {
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You cancelled the attack", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                } else {
                                    Unit* target = enemiesPointerV[enemyNum];
                                    dung->getCurrentChamber()->getBattle()->currentTurnAttack(target);
                                    // BattleLogs::addLog(ally->getName() + " attacked\n" + target->getName() + "\nAnd dealt " + to_string(target->calculateDamage(ally->getattackDamage().calculateValue(), target->getDefense().calculateValue())) + " Damage");
                                    cli_menu::showBattleLogs(target);
                                    Character* allyChar = dynamic_cast<Character*>(player.front());
                                    // int expRemainder;
                                    
                                    currentChamber->nextTurn();
                                }
                                
                            } else if (action == 1) {
                                Character* allyChar = dynamic_cast<Character*>(player.front());
                                vector<Potion*> potions;
                                vector<string> potionsV;
                                for (auto potion : allyChar->getInventory().backpack) {
                                    if (dynamic_cast<Potion*>(potion.first)) {
                                        // cout << potion.first->getName() << endl;
                                        potions.push_back(dynamic_cast<Potion*>(potion.first));
                                        potionsV.push_back(potion.first->getName());
                                    }
                                }
                                if (potionsV.empty()) {
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You don't have any potions", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                } else {
                                    potionsV.push_back("Cancel");
                                    int potid = cli_menu::runBattleMenu(potionsV, "Pick a Potion", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    if (potid == potionsV.size() - 1) {
                                        cli_menu::runBattleMenu(cli_menu::okayStringV, "You cancelled the potion use", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    } else {
                                        dung->getCurrentChamber()->getBattle()->currentTurnUsePotion(potions[potid]);
                                        cli_menu::runBattleMenu(cli_menu::okayStringV, ally->getName() + " used\n" + potions[potid]->getName(), ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));

                                        currentChamber->nextTurn();
                                    }
                                }
                                // int potid = cli_menu::runBattleMenu(ItemFactory::getAllPotionsNames(), "Pick a Potion", ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                // vector<Potion*> potions = ItemFactory::getAllPotionsObjects();
                                // if (dynamic_cast<Character*>(ally)->getInventory().checkExistAny(potions[potid])) {
                                //     dung->getCurrentChamber()->getBattle()->currentTurnUsePotion(potions[potid]);
                                //     cli_menu::runBattleMenu(cli_menu::okayStringV, ally->getName() + " used\n" + potions[potid]->getName(), ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                // } else {
                                //     cli_menu::runBattleMenu(cli_menu::okayStringV, "You don't have that potion", ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                // }

                                
                            } else if (action == 2) {
                                // Use Skill
                                if (dung->getCurrentChamber()->getCurrentActiveUnit()->effectsHasFlag("silenced")) {
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You can't use skill because\nYour are silenced", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    break;
                                }
                                // ally->addSkill(SkillRegistry::getSkill("dragon").get());
                                // ally->addSkill(SkillRegistry::getSkill("dragon2").get());
                                // ally->addSkill(SkillRegistry::getSkill("dragon3").get());
                                // ally->addSkill(SkillRegistry::getSkill("nuke").get());

                                vector<string> skillsV;
                                vector<Skill*> skillsPointerVAll = ally->getSkills();
                                vector<Skill*> skillsPointerV;
                                for (auto skill : skillsPointerVAll) {
                                    if (ally->canUseSkill(*skill)) {
                                        skillsPointerV.push_back(skill);
                                        skillsV.push_back(skill->getName() + " (" + to_string(skill->getManaCost()) + " Mana)");
                                    }
                                }
                                if (skillsV.empty()) {
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You don't have any skills", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    
                                } else {
                                    Character* allyChar = dynamic_cast<Character*>(player.front());
                                    skillsV.push_back("Cancel");
                                    int skillNum = cli_menu::runBattleMenu(skillsV, "Choose Skill to Use", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    if (skillNum == skillsV.size() - 1) {
                                        cli_menu::runBattleMenu(cli_menu::okayStringV, "You cancelled the skill use", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    } else {
                                        // Use Skill
                                        Skill* target = skillsPointerV[skillNum];

                                    vector<string> unitsV;
                                    vector<Unit*> unitsPointerV;
                                    for (auto unit : cli_menu::unitQueToVector(dung->getCurrentChamber()->getAllies())) {
                                        unitsV.push_back(unit->getName());
                                    }

                                    for (auto unit : cli_menu::unitQueToVector(dung->getCurrentChamber()->getEnemies())) {
                                        unitsV.push_back(unit->getName());
                                    }

                                    for (auto unit : cli_menu::unitQueToVector(dung->getCurrentChamber()->getAllies())) {
                                        unitsPointerV.push_back(unit);
                                    }

                                    for (auto unit : cli_menu::unitQueToVector(dung->getCurrentChamber()->getEnemies())) {
                                        unitsPointerV.push_back(unit);
                                    }

                                    int targetNum = cli_menu::runBattleMenu(unitsV, ally->getName() + "Choose a target\nto use the skill to", ally, unitsPointerV, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    
                                    dung->getCurrentChamber()->getBattle()->currentTurnUseSkillTo(unitsPointerV[targetNum], target);
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, ally->getName() + " used\n" + target->getName(), ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    cli_menu::showBattleLogs();
                                    // while (allyChar->getExp() >= allyChar->getExpToLevelUp()) {
                                    //     // expRemainder = allyChar->getExp() - allyChar->getExpToLevelUp();
                                    //     cli_menu::runBattleMenu(cli_menu::okayStringV, allyChar->getName() + " leveled up!\n" + allyChar->getName() + "is now level " + to_string(allyChar->getLevel()), ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies());));
                                    //     allyChar->levelUp();
                                    // }
                                    currentChamber->nextTurn();
                                    }
                                    
                                }
                            
                            } else if (action == 3) {
                                // Skip Turn
                                cli_menu::runBattleMenu(cli_menu::okayStringV, "You skipped this turn", ally, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                currentChamber->nextTurn();
                                
                            } else if (action == 4) {
                                // Run Away
                                int conf = cli_menu::runBattleMenu(cli_menu::yesNoStringV, "Yakin kah?\nBayu sang pahlawan\ntidak pernah lari\ndan selalu menelusuri\nseluruh dungeon...", ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                if (conf == 0) {
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You ran away from the battle", ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    ranAway = true;
                                    break;
                                } else {
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "Bayu bangga denganmu.", ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                }
                            } else if (action == 5) {
                                vector<string> enemiesV;
                                vector<Unit*> enemiesPointerV;
                                queue<Unit*> enemiesQ = dung->getCurrentChamber()->getEnemies();
                                while (!enemiesQ.empty()) {
                                    enemiesV.push_back(enemiesQ.front()->getName());
                                    enemiesPointerV.push_back(enemiesQ.front());
                                    enemiesQ.pop();
                                }
                                enemiesV.push_back("Return");
                                while (true) {
                                    int enemyNum = cli_menu::runBattleMenu(enemiesV, "Go Up or Down to Switch Between Enemies\nto See Their Stats", ally, enemiesPointerV, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                    if (enemyNum == enemiesV.size() - 1) {
                                        cli_menu::runBattleMenu(cli_menu::okayStringV, "You're done observing the enemies", ally, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                                        break;
                                    }
                                }
                            } else if (action == 6) {
                                // M?yst#r10us_**
                                Character* chara = dynamic_cast<Character*>(player.front());
                                int myster = cli_menu::runBattleMenu(cli_menu::yesNoStringV, "Jangan masuk, hanya orang sigma\nyang diperbolehkan!", ally);
                                if (myster == 0) {

                                    cli_menu::runMenu(cli_menu::okayStringV, "M I  S   T   E  R I", IOHandler::berkah);
                                    string code = "apalah";
                                    vector<string> cheatOptions = {"ADD_GOLD", "HESOYAM", "BAYUSANGPAHLAWAN", "NO_GOD_MODE", "FINISH_DUNGEON"};
                                    bool keluar = false;
                                    while (!isStringEqual(code, "back"/*  */)) {
                                        clearScreen();
                                        std::string code = inputCodeCheat();
                                        if (isStringEqual(code, "back")) {
                                            cli_menu::runMenu(cli_menu::okayStringV, "???????????????????\nKau masih goyah..\nCari tahu lebih jauh\ntentang legenda Bayu..");
                                            break;
                                        }
                                        else if (isStringEqual(code, "ADD_GOLD")) {
                                            character->addGold(10000);
                                            printAnimatedBayu(IOHandler::bayuSangPahlawan);
                                            cli_menu::runMenu(cli_menu::okayStringV, "Added 1000 gold to player.\n", IOHandler::berkah);
                                        } else if (isStringEqual(code, "HESOYAM")) {
                                            vector<Item*> items = ItemFactory::getAllArmorObjects();
                                            for (auto item : items) {
                                                if (item->getId() == "bayu_helmet") {
                                                    character->getInventory().add(item, 1);
                                                    character->getInventory().equip(item);
                                                } else if (item->getId() == "bayu_chestplate") {
                                                    character->getInventory().add(item, 1);
                                                    character->getInventory().equip(item);
                                                } else if (item->getId() == "bayu_leggings") {
                                                    character->getInventory().add(item, 1);
                                                    character->getInventory().equip(item);
                                                }
                                            }
                                            character->addGold(500);
                                            character->heal(character->getMaxHealth().calculateValue());
                                            printAnimatedBayu(IOHandler::bayuSangPahlawan);
                                        } else if (isStringEqual(code, "BAYUSANGPAHLAWAN")) {
                                            player.front()->setGodMode(true);
                                            printAnimatedBayu(IOHandler::bayuSangPahlawan);
                                            cli_menu::runMenu(cli_menu::okayStringV, "God mode activated for player.\nBerkah bayu menghampirimu..", IOHandler::berkah);
                                        } else if (isStringEqual(code, "NO_GOD_MODE")) {
                                            player.front()->setGodMode(false);
                                            cli_menu::runMenu(cli_menu::okayStringV, "God mode deactivated for player.\nBayu telah meninggalkanmu..", IOHandler::berkah);
                                        } else if (isStringEqual(code, "FINISH_DUNGEON")) {
                                            dung->setChamberLeft(0);
                                            printAnimatedBayu(IOHandler::bayuSangPahlawan);
                                            cli_menu::runMenu(cli_menu::okayStringV, "Dungeon finished.\n", IOHandler::berkah);
                                        } else if (isStringEqual(code, "back")) {
                                            cli_menu::runMenu(cli_menu::okayStringV, "???????????????????\nKau masih goyah..\nCari tahu lebih jauh\ntentang legenda Bayu..");
                                            keluar = true;
                                            break;
                                        } else {
                                            cli_menu::runMenu(cli_menu::okayStringV, "Kamu bohong, Bayu Sang Pahlawan\ntidak pernah mengatakan hal seperti itu...");
                                        }
                                    }
                                } else {
                                cli_menu::runMenu(cli_menu::okayStringV, "???????????????????\nKau masih goyah..\nCari tahu lebih jauh\ntentang legenda Bayu..");
                                }
                                // while (chara->getExp() >= chara->getExpToLevelUp()) {
                                //     // expRemainder = chara->getExp() - chara->getExpToLevelUp();
                                //     cli_menu::runBattleMenu(cli_menu::okayStringV, chara->getName() + " leveled up!\n" + chara->getName() + "is now level " + to_string(chara->getLevel()), ally);
                                //     chara->levelUp();
                                // }
                            }
                        }
                        else if (dung->getCurrentChamber()->getCurrentTurn() == ENEMY_TURN) {
                            Unit* enemy = dung->getCurrentChamber()->getCurrentActiveUnit();
                            cli_menu::runBattleMenu(cli_menu::okayStringV, "Enemy's Turn", nullptr, {}, cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getAllies()), cli_menu::unitQueToVector(dung->getCurrentChamber()->getBattle()->getEnemies()));
                            vector<string> alliesV;
                            vector<Unit*> alliyPointerV;
                            queue<Unit*> alliesQ = dung->getCurrentChamber()->getAllies();
                            while (!alliesQ.empty()) {
                                alliesV.push_back(alliesQ.front()->getName());
                                alliyPointerV.push_back(alliesQ.front());
                                alliesQ.pop();
                            }
                            int allyNum = rand() % alliesV.size();
                            Unit* target = alliyPointerV[allyNum];
                            dung->getCurrentChamber()->getBattle()->currentEnemyDecideMove(target);
                            cli_menu::showBattleLogs(target);
                            currentChamber->nextTurn();
                        }
                        cout << "Di sini" << endl;
                        if (dung->getCurrentChamber()->checkBattleStatus()) {
                            if (dung->getCurrentChamber()->checkCurrentWinOrLose() == WIN_BATTLE) {
                                if (dung->getChamberLeft() > 1) {
                                // Character* allyChar = dynamic_cast<Character*>(player.front());
                                cli_menu::runBattleMenu(cli_menu::okayStringV, "You won the battle!\nYou gained " + to_string(dungExpReward) + " Exp\nand " + to_string(dungGoldReward) + " gold" + "\nAdvancing to the next chamber...");
                                character->addGold(dungGoldReward);
                                character->addExp(dungExpReward);
                                while (character->getExp() >= character->getExpToLevelUp()) {
                                    // expRemainder = character->getExp() - character->getExpToLevelUp();
                                    character->levelUp();
                                    cli_menu::runBattleMenu(cli_menu::okayStringV, character->getName() + " leveled up!\n" + character->getName() + " is now level " + to_string(character->getLevel()));
                                    
                                    }    
                                }
                                else {

                                    cli_menu::runBattleMenu(cli_menu::okayStringV, "You won the battle!\nYou have cleared the dungeon!");
                                    dung->nextChamber();
                                    break;
                                }
                                dung->nextChamber();
                            } else {
                                cli_menu::runBattleMenu(cli_menu::okayStringV, "You lost the battle!");
                            }
                        }
                        cout << "Di situ" << endl;
                        // currentChamber->nextTurn();
                    }
                    if (dung->checkLose()) {
                        cli_menu::runBattleMenu(cli_menu::okayStringV, "You lost the dungeon!\nYou lost " + std::to_string(dungGoldReward) + " Gold and " + std::to_string(dungExpReward) + " Exp");
                        character->removeGold(dungGoldPenalty);
                        character->removeExp(dungExpPenalty);
                        // cli_menu::err_msg = "You lost " + std::to_string(dungGoldReward) + " Gold and " + std::to_string(dungExpReward) + " Exp";
                        break;
                    }
                    if (dung->checkDungeonFinished()) {
                        // cli_menu::runBattleMenu(cli_menu::okayStringV, "You finished the dungeon!\nYou gained " + std::to_string(dungGoldReward) + " Gold\nand " + std::to_string(dungExpReward) + " Exp");
                        character->addGold(dungGoldReward);
                        character->addExp(dungExpReward);
                        // cli_menu::err_msg = "You gained " + std::to_string(dungGoldReward) + " Gold and " + std::to_string(dungExpReward) + " Exp";
                        break;
                    }
                    if (ranAway) {
                        cli_menu::runBattleMenu(cli_menu::okayStringV, "You ran away from the dungeon!\nYou lost " + std::to_string(dungGoldReward) + " Gold and " + std::to_string(dungExpReward) + " Exp");
                        character->removeGold(dungGoldPenalty);
                        character->removeExp(dungExpPenalty);
                        // cli_menu::err_msg = "You lost " + std::to_string(dungGoldReward) + " Gold and " + std::to_string(dungExpReward) + " Exp";
                        break;
                    }
                }
                shop.restock();
                character->reset();
                location = MAIN_MENU;
                break;
            }
            
            // break; // jika case valid (1/2), keluar loop
        }
    
    }

    return 0;
}

