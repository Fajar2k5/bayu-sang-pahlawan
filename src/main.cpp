#include "../include/ItemFactory.hpp"


int main(){
    ItemFactory itemFactory;
    
    Weapon sword(1, "Sword", "A", {}, 10, 5);
    Armor shield(2, "Shield", "B", {}, 8);
    Pendant amulet(3, "Amulet", "C", {});
    Potion healthPotion(4, "Health Potion", "D", {});

    itemFactory.registerWeapon(sword);
    itemFactory.registerArmor(shield);
    itemFactory.registerPendant(amulet);
    itemFactory.registerPotion(healthPotion);
    return 0;
}