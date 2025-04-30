#include <iostream>
#include <string>
using namespace std;

void lore() {
    cout << "Dunia kini dihantui oleh gate-gate muncul di Ketalen, Fajar sang Pecundang melarikan diri dan tidak mau melindungi kota. Kini tersisa Bayu seorang diri berusaha melindungi warga Rohingya. Bayu harus mencegah terjadinya dungeon break agar kota tidak dipenuhi seisi monster. Oleh karena itu, Bayu harus memasuki satu persatu dungeon yang muncul serta menghabisi seluruh musuh di dalamnya. Kisah bayu sang pahlawan dimulai di sini!" << endl;
}

void printWelcome() {
cout << "╦╔═╦╔═╗╔═╗╦ ╦  ╔╗ ╔═╗╦ ╦╦ ╦  ╔═╗╔═╗╔╗╔╔═╗  ╔═╗╔═╗╦ ╦╦  ╔═╗╦ ╦╔═╗╔╗╔" << endl;
cout << "╠╩╗║╚═╗╠═╣╠═╣  ╠╩╗╠═╣╚╦╝║ ║  ╚═╗╠═╣║║║║ ╦  ╠═╝╠═╣╠═╣║  ╠═╣║║║╠═╣║║║" << endl;
cout << "╩ ╩╩╚═╝╩ ╩╩ ╩  ╚═╝╩ ╩ ╩ ╚═╝  ╚═╝╩ ╩╝╚╝╚═╝  ╩  ╩ ╩╩ ╩╩═╝╩ ╩╚╩╝╩ ╩╝╚╝" << endl;
cout << "> Enter" << endl;
}

void printMenu() {
    cout << "1. New Game" << endl;
    cout << "2. Load Game" << endl;
    cout << "3. Exit" << endl;
    cout << "> Enter your choice: ";
}

void makeCharacter() {
    cout << "Choose your character:" << endl;
    cout << "1. Fighter" << endl;
    cout << "2. Berserker" << endl;
    cout << "3. Mage" << endl;
    cout << "4. Necromancer" << endl;
    cout << "> Enter your choice: ";
}

void 

void printGameOver() {
    cout << "Game Over!" << endl;
    cout << "You have been defeated." << endl;
}

void printVictory() {
    cout << "Congratulations!" << endl;
    cout << "You have defeated all the enemies." << endl;
}



int main() {
    lore();
    printWelcome();
    cout << "> Enter" << endl;
    return 0;
}