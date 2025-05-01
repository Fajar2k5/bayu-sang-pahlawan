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
    Character* character = nullptr;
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
                    character = createCharacter();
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
        while (true){
        std::vector<std::string> options = {"1. Dungeon", "2. Shop", "3. Inventory & Equip", "4. Skill", "5. Exit", "6. ???????"};
        int choice = cli_menu::runMenu(options, "Main Menu");
        std::cout << "You chose: " << options[choice] << "\n";
        if (choice == 4) {
            break;
        }
        character->addGold(200000);
        switch (choice) {
        case 0:
            // Dungeon
            break;
        case 1:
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
        break;
        case 2:                                 
        {   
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
                        std::cin >> col;
                        if (col == "back") {
                            break;
                        }
                        int rowInt = std::stoi(row);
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
                    pressEnterToContinue();
                } else if (choice == 1) {
                    character->getInventory().displayBackpack();
                    try {
                        std::cout << "Enter row and column of the item you want to equip (or type 'back' to return): ";
                        std::string row, col;
                        std::cin >> row;
                        if (row == "back") {
                            break;
                        }
                        std::cin >> col;
                        if (col == "back") {
                            break;
                        }
                        int rowInt = std::stoi(row);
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
                    }
                    pressEnterToContinue();
                } else if (choice == 2) {
                    character->getInventory().displayEquipment();
                    std::cout << "Enter the type of item you want to remove (Weapon, Helmet, Armor, Leg Armor, Pendant): ";
                    try {
                        std::string itemType;
                        std::cin >> itemType;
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
                    character->getInventory().displayBackpack();
                    try {
                        std::cout << "Enter row and column of the item you want to move (or type 'back' to return): ";
                        std::string row, col;
                        std::cin >> row;
                        if (row == "back") {
                            break;
                        }
                        std::cin >> col;
                        if (col == "back") {
                            break;
                        }
                        int rowInt = std::stoi(row);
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
                    pressEnterToContinue();
                } else if (choice == 4) {
                    break;

                } else {
                    std::cout << "Invalid choice. Please try again.\n";
                }
            }
            pressEnterToContinue();

        }
        
        default:
            break;
        }
    }
    }
    
    return 0;
}