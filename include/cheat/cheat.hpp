#ifndef CHEAT_H
#define CHEAT_H

#include <string>

class Character;
class Dungeon;

void cheatOutCombat(Character& c, std::string input);
void cheatInCombat(Dungeon& d, Character& c, std::string input);

#endif