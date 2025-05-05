#include "../include/dungeon/dungeon.hpp"
#include "../../include/unit/character/character.hpp"
#include "../../include/items/Weapon.hpp"
#include "../../include/items/Armor.hpp"
#include "../../include/items/Pendant.hpp"
#include "../../include/inventory/Inventory.hpp"
#include <iostream>
#include <string>
#include <sstream>

void cheatOutCombat(Character& player,string cheatCode) {
    stringstream ss(cheatCode);
    string command;
    ss >> command;
    if (command == "ADD_GOLD") {
        int amount = 1000;
        if (ss >> amount){}
        player.addGold(amount);
    } else if (command == "HESOYAM") {
        Weapon* weapon = new Weapon("GSW","Sword of Destiny", "S", {}, 500);
        Armor* headArmor = new Armor("GHE","Helmet of Destiny", "S", {}, "Head", 500);
        Armor* chestArmor = new Armor("GCP","Chestplate of Destiny", "S", {}, "Chest", 500);
        Armor* legArmor = new Armor("GLE","Leggings of Destiny", "S", {}, "Leg", 500);
        Pendant* pendant = new Pendant("GPD","Pendant of Destiny", "S", {});
        player.getInventory().add(weapon, 1);
        player.getInventory().add(headArmor, 1);
        player.getInventory().add(chestArmor, 1);
        player.getInventory().add(legArmor, 1);
        player.getInventory().add(pendant, 1);
        player.addGold(1000);
        player.heal(player.getMaxHealth().calculateValue());
    } else if (command == "BAYUSANGPAHLAWAN"){
        player.reset();
        player.godMode = true;
    } else if (command == "NO_GOD_MODE"){
        player.godMode = false;
    } else if (command == "ADD_EXP"){
        player.addExp(100000);
        while (player.getExp() >= player.getExpToLevelUp())
        {
            player.levelUp();
        }
    } 
}

void cheatInCombat(Dungeon& dungeon,Character& player,string cheatCode) {
    stringstream ss(cheatCode);
    string command;
    ss >> command;
    if (command == "ADD_HP") {
        int amount;
        if (ss >> amount){}
        player.heal(amount);
        std::cout << "Added " << amount << " HP to player.\n";
    }  else if (command == "DEBUFF") {
        // player.activeEffects.clear(); // perlu nambahin getter active effect di unit
        std::cout << "All debuffs removed from player.\n";
    }  else if (command == "FINISH_DUNGEON") {
        while (!dungeon.checkDungeonFinished()) {
            dungeon.nextChamber();
        }
        player.addGold(dungeon.getGoldReward());
        player.addExp(dungeon.getExpReward());
        std::cout << "Dungeon finished.\n";
    } 
    
    
}
