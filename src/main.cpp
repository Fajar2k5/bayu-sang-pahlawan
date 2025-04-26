#include "../include/ItemFactory.hpp"


int main(){
    ItemFactory itemFactory;
    
    Weapon sword("W1", "Sword", "A", {}, 10, 5);
    Armor shield("A1", "Shield", "B", {}, 8);
    Pendant amulet("MMM", "Amulet", "C", {});
    Potion healthPotion("KLL", "Health Potion", "D", {});

    itemFactory.registerWeapon(sword);
    itemFactory.registerArmor(shield);
    itemFactory.registerPendant(amulet);
    itemFactory.registerPotion(healthPotion);
    return 0;
}