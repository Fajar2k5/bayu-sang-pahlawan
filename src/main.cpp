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
#include "../include/dungeon/dungeon.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <limits>
#include <chrono>
#include <iomanip>
#include <thread>
#include "../include/ui/IOHandler.hpp"
#include <queue>

// Locations ID
#define MAIN_MENU 0
#define DUNGEON 1
#define SHOP 2
#define INVENTORY 3
#define SKILL 4
#define CHEAT 5


using namespace std;

void printAnimated(const std::string& text, int delayMs = 20) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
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
    printAnimated(IOHandler::bayuSangPahlawan, 1);
    clearScreen();
    IOHandler::showMessage(IOHandler::berkah);
    printAnimated("Anda telah mengingat perkataan Bayu Sang Pahlawan dengan baik!", 20); cout << std::endl;
}

Character* createCharacter() {
    IOHandler::showMessage(IOHandler::newCharacter);
    int characterType = chooseCharacter();
    clearScreen();
    IOHandler::showMessage(IOHandler::newCharacter);
    string name = inputName();
    clearScreen();

    Character* character = nullptr;
    Inventory* inventory = new Inventory();

    if (characterType == 1) {
        character = new Assassin(
            name,  1, 100, 40, 5, 2, 0, 10, 10, 10,
            vector<Skill*>(), 0, 0, 0,
            inventory, 100, 20, 1.5
        );
        inventory->setCharacter(character);
    } else if (characterType == 2) {
        character = new Berserker(
            name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
            vector<Skill*>(), 0, 0, 0,
            inventory, 100
        );
        inventory->setCharacter(character);
    } else if (characterType == 3) {
        character = new Fighter(
            name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
            vector<Skill*>(), 0, 0, 0,
            inventory, 100, 20
        );
        inventory->setCharacter(character);
    } else if (characterType == 4) {
        character = new Mage(
            name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
            vector<Skill*>(), 0, 0, 0,
            inventory, 100, 5
        );
        inventory->setCharacter(character);
    } else if (characterType == 5) {
        character = new Necromancer(
            name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
            vector<Skill*>(), 0, 0, 0,
            inventory, 100, vector<Mob*>(), 50
        );
        inventory->setCharacter(character);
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
            character = new Assassin(name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
                vector<Skill*>(), 0, 0, 0, inventory, 100, 20, 1.5);
            inventory->setCharacter(character);
        } else if (characterType == 2) {
            character = new Berserker(name,  1, 100, 40, 5, 2, 0, 10, 10, 10,
                vector<Skill*>(), 0, 0, 0, inventory, 100);
                inventory->setCharacter(character);
        } else if (characterType == 3) {
            character = new Fighter(name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
                vector<Skill*>(), 0, 0, 0, inventory, 100, 20);
            inventory->setCharacter(character);
        } else if (characterType == 4) {
            character = new Mage(name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
                vector<Skill*>(), 0, 0, 0, inventory, 100, 5);
            inventory->setCharacter(character);
        } else if (characterType == 5) {
            character = new Necromancer(name, 1, 100, 40, 5, 2, 0, 10, 10, 10,
                vector<Skill*>(), 0, 0, 0, inventory, 100, vector<Mob*>(), 50);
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
    SkillTree tree = SkillTree::growTreeFromFile("data/tree.txt");
    ItemFactory::registerItemsFromFile("data/items.txt");
    Shop shop;
    shop.loadFromFile("data/shop.txt");
    MobFactory::registerMobsFromFile("data/mobs.txt");

    BasicMob mob = MobFactory::createRandomBasicMob();
    // mob.display();

    queue<Unit*> player = {};
    std::vector<std::string> dungeonOptions = {"1. Enter Dungeon", "2. Return"};
    int dungeonChoice;

    IOHandler::showMessage(IOHandler::lore);
    printWelcome();

    clearScreen();
    IOHandler::showMessage(IOHandler::title);

    int command;
    Character* character = nullptr;
    int choice;

    while (true) {
        showMenu();
        cin >> command;
        clearScreen();

        switch (command) {
            case 1: {
                printAnimated(IOHandler::lore, 20);
                std::this_thread::sleep_for(std::chrono::seconds(3));
                IOHandler::showMessage(IOHandler::musuh); cout << std::endl;
                cout << "> Press Enter to continue" << endl;
                if (pressEnterToContinue()) {
                    clearScreen();
                }
                printWelcome();
                if (pressEnterToContinue()) {
                    clearScreen();
                    character = createCharacter();
                    player.push(character);
                    if (player.empty()) throw std::runtime_error("Player queue is empty.");
                    if (player.front() == nullptr) throw std::runtime_error("Player character is null.");
                }
                break;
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


        // std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. Skill", "5. Save", "6. Exit", "7. Misterious"};
        // choice = cli_menu::runMenu(options, "Main Menu");
        // std::cout << "You chose: " << options[choice] << "\n";
        while (true) {
            IOHandler::showMessage(IOHandler::title);
            std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. Skill", "5. Save", "6. Exit", "7. Misterious"};
            choice = cli_menu::runMenu(options, "Main Menu", IOHandler::title);
            std::cout << "You chose: " << options[choice] << "\n";
        if (choice == 5) {
            IOHandler::showMessage(IOHandler::exitScreen);
            std::this_thread::sleep_for(std::chrono::seconds(3));
            return 0;
        }
        else if (choice == 6)
        {
            IOHandler::showMessage(IOHandler::berkah);
            string code = "apalah";
            vector<string> cheatOptions = {"ADD_GOLD", "HESOYAM", "BAYUSANGPAHLAWAN", "NO_GOD_MODE"};
            while (!isStringEqual(code, "back")) {
                std::string code = inputCodeCheat();
                if (isStringEqual(code, "back")) {
                    clearScreen();
                    IOHandler::showMessage(IOHandler::title);
                    std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. Skill", "5. Save", "6. Exit", "7. Misterious"};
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
                        } else {
                            std::cout << "God mode deactivated for player.\n";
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
                    choice = cli_menu::runMenu(options, "Pick Dungeon Rank to Enter", IOHandler::dungeonBanner);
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
             int choice = cli_menu::runMenu(options, "Shop");
            if (choice == 0) {
                shop.display("Weapon");
                try {
                    int totalItems = shop.getWeaponStocks().size();
                    std::cout << "Pilih nomor item yang ingin dibeli: \n";
                    string index, itemID,amount,rarity;
                    cin >> index;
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
                shop.display("Armor");
                int totalItems = shop.getArmorStocks().size();
                std::cout << "Pilih nomor item yang ingin dibeli: \n";
                string index, itemID,amount,rarity;
                try {
                    cin >> index;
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
                shop.display("Potion");
                try {
                    int totalItems = shop.getPotionStocks().size();
                    std::cout << "Pilih nomor item yang ingin dibeli: \n";
                    string index, itemID,amount,rarity;
                    cin >> index;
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
                shop.display("Pendant");
                try {
                    int totalItems = shop.getPendantStocks().size();
                    std::cout << "Pilih nomor item yang ingin dibeli: \n";
                    string index, itemID,amount,rarity;
                    cin >> index;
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
                character->getInventory().displayBackpack();
                std::cout << "Enter the item ID and amount of the item you want to sell: \n";
                string itemID, amount;
                cin >> itemID >> amount;
                int amountInt = std::stoi(amount);
                try {
                    shop.sellItem(*character, itemID, character->getInventory(), amountInt);
                } catch (const ShopException& e) {
                    std::cout << e.what() << std::endl;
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
                int choice = cli_menu::runMenu(options, "Inventory");
                if (choice == 0) {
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
                        } else {
                            throw InvalidItemException("No item found at that position.");
                        } 
                    } catch (const std::invalid_argument&) {
                        std::cout << "Invalid input. Please enter numeric row and column.\n";
                    } catch (const InventoryException& e) {
                        std::cout << e.what() << std::endl;
                    } 
                    // pressEnterToContinue();
                } else if (choice == 1) {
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
                        } else {
                            throw InventoryException("No item found at that position.");
                        }
                    } catch (const std::invalid_argument&) {
                        std::cout << "Invalid input. Please enter numeric row and column.\n";
                    } catch (const InventoryException& e) {
                        std::cout << e.what() << std::endl;
                    } 
                    // pressEnterToContinue();
                } else if (choice == 2) {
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
                    // pressEnterToContinue();
                } else if (choice == 3) {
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
                        } else {
                            throw InventoryException("No item found at that position.");
                        }
                    } catch (const std::invalid_argument&) {
                        std::cout << "Invalid input. Please enter numeric row and column.\n";
                    } catch (const InventoryException& e) {
                        std::cout << e.what() << std::endl;
                    }
                    // pressEnterToContinue();
                } else if (choice == 4) {
                    break;

                } else {
                    std::cout << "Invalid choice. Please try again.\n";
                }
                // pressEnterToContinue();
            }
         
            }
            else if (choice == 3) {
                // Skill
            }
            else if (choice == 4) {
                // Exit
            }
            else if (choice == 5) {
                // ???????
            }
            else {
                cli_menu::err_msg = "Invalid choice. Please try again.";
            }
                
            while (location == DUNGEON) {
                
                if (player.front()->getLevel() < dungMinPlayerLvl) {
                    cli_menu::err_msg = "You are not strong enough to enter this dungeon.";
                    break;
                }
                Character* character = dynamic_cast<Character*>(player.front());
                if (!character) {
                    throw DungeonLogicException("Failed to cast player to character.");
                    break;
                }
                if (character->getGold() < dungEntryCost) {
                    cli_menu::err_msg = "You do not have enough gold to enter this dungeon.";
                    break;
                }
                Dungeon* dung = new Dungeon(dungRank, dungGoldReward, dungExpReward,
                dungGoldPenalty, dungExpPenalty, player);

                    character->removeGold(dungEntryCost);
                    cli_menu::err_msg = "Gold deducted: " + std::to_string(dungEntryCost) + ". You are entering the dungeon";
                    int action;
                    while (!(dung->checkDungeonFinished())) {
                        while (!(dung->getCurrentChamber()->checkBattleStatus())) {
                            if (dung->getCurrentChamber()->getCurrentTurn() == PLAYER_TURN) {
                                action = cli_menu::runBattleMenu(cli_menu::battleOptions, dung->getCurrentChamber()->getBattle()->getAllyTurns().front()->getName(), character->getCharacterType());
                                if (action == 0) {
                                    // Attack
                                    vector<string> enemiesV;
                                    vector<Unit*> enemiesPointerV;
                                    queue<Unit*> enemiesQ = dung->getCurrentChamber()->getEnemies();
                                    while (!enemiesQ.empty()) {
                                        enemiesV.push_back(enemiesQ.front()->getName());
                                        enemiesPointerV.push_back(enemiesQ.front());
                                        enemiesQ.pop();
                                    }
                                    int enemyNum = cli_menu::runBattleMenu(enemiesV, "Choose Enemy to Attack", character->getCharacterType());
                                    Unit* target = enemiesPointerV[enemyNum];
                                    dung->getCurrentChamber()->getBattle()->currentTurnAttack(target);
                                } else if (action == 1) {
                                    // Use Item
                                    
                                } else if (action == 2) {
                                    // Use Skill
                                    
                                } else if (action == 3) {
                                    // Skip Turn
                                    
                                } else if (action == 4) {
                                    // Run Away
                                    
                                }
                            }
                            dung->getCurrentChamber()->getBattle()->nextTurn();
                        }
                    }
                    break;
                }

            // break; // jika case valid (1/2), keluar loop
        }
    
    }

    return 0;
}

