#ifndef IOHANDLER_HPP
#define IOHANDLER_HPP
#include <string>
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include "../unit/unit.hpp"

#include <vector>
#include "../unit/character/character.hpp"
#include "../unit/character/fighter.hpp"
#include "../unit/character/berserker.hpp"
#include "../unit/character/assassin.hpp"
#include "../unit/character/mage.hpp"
#include "../unit/character/necromancer.hpp"
#include "BattleLogs.hpp"


#pragma once
#include <iomanip>
using namespace std;

class IOHandler {
    public:
        static const std::string bayuSangPahlawan;
        static const std::string musuh;
        static const std::string title;
        static const std::string character;
        static const std::string berkah;
        static const std::string newCharacter;
        static const std::string skill;
        static const std::string lore;
        static const std::string exitScreen;
        static const std::string battleBanner;
        static const std::string shopBanner;
        static const std::string inventoryBanner;
        static const std::string skillBanner;
        static const std::string saveBanner;
        static const std::string fighter;
        static const std::string berserker;
        static const std::string assassin;
        static const std::string mage;
        static const std::string necromancer;
        static const std::string dungeonBanner;
        static const std::string enemyTurn;
        static const std::string yourTurn;
        static void showMessage(const std::string& msg);
        static void showSkillMenu();
        static void showMenu();
        static void clearScreen();
        static void printWelcome();
        static void printCharacterCreation();
        static bool characterConfirmation(Character* character);
};


// Contoh penggung
// #include "menu.hpp"
// #include <iostream>

// int main() {
//     std::vector<std::string> options = {"Start", "Load", "Settings", "Quit"};
//     int choice = cli_menu::runMenu(options, "Main Menu");
//     std::cout << "You chose: " << options[choice] << "\n";
//     return 0;
// }

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

namespace cli_menu {

vector<string> getDisplayLines(Unit* unit) {
    stringstream ss;
    streambuf* old = cout.rdbuf();
    cout.rdbuf(ss.rdbuf());
    unit->display();
    cout.rdbuf(old);

    vector<string> lines;
    string line;
    while (getline(ss, line)) {
        lines.push_back(line);
    }
    return lines;
}

void displayUnits(const vector<Unit*>& allies, const vector<Unit*>& enemies) {
    size_t allyCount = allies.size();
    size_t enemyCount = enemies.size();

    size_t maxRows = max(allyCount, (enemyCount + 1) / 2);  // ceiling(enemyCount / 2)

    for (size_t row = 0; row < maxRows; ++row) {
        // Get lines for each unit
        vector<string> allyLines;
        vector<string> enemy1Lines;
        vector<string> enemy2Lines;

        if (row < allyCount) allyLines = getDisplayLines(allies[row]);
        if (row * 2 < enemyCount) enemy1Lines = getDisplayLines(enemies[row * 2]);
        if (row * 2 + 1 < enemyCount) enemy2Lines = getDisplayLines(enemies[row * 2 + 1]);

        // Find the tallest unit block in this row
        size_t maxLines = max({allyLines.size(), enemy1Lines.size(), enemy2Lines.size()});

        for (size_t i = 0; i < maxLines; ++i) {
            string allyLine = i < allyLines.size() ? allyLines[i] : "";
            string enemy1Line = i < enemy1Lines.size() ? enemy1Lines[i] : "";
            string enemy2Line = i < enemy2Lines.size() ? enemy2Lines[i] : "";

            cout << left << setw(35) << allyLine
                    << setw(35) << enemy1Line
                    << setw(35) << enemy2Line << endl;
        }
        cout << endl;
    }
}
    

static std::string err_msg;
static std::queue<std::string> battleLogs = {};

#ifdef _WIN32
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void setColor(bool selected) {
    if (selected)
        SetConsoleTextAttribute(hConsole, BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    else
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}
void resetColor() {
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}
#else
void setBufferedInput(bool enable) {
    static termios oldt, newt;
    if (!enable) {
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    } else {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    }
}
void setColor(bool selected) {
    if (selected)
        std::cout << "\033[7m\033[36m";  // inverted + cyan
    else
        std::cout << "\033[32m";        // green
}
void resetColor() {
    std::cout << "\033[0m";
}
#endif

std::string repeat(const std::string& str, int count) {
    std::string result;
    for (int i = 0; i < count; ++i) {
        result += str;
    }
    return result;
}

int getMaxOptionWidth(const std::vector<std::string>& options) {
    int maxLen = 0;
    for (const auto& opt : options)
        if (opt.length() > maxLen) maxLen = opt.length();
    return maxLen;
}

int getMax2(int a, int b) {
    return (a > b) ? a : b;
}  

std::vector<Unit*> unitQueToVector(const std::queue<Unit*>& q) {
    std::vector<Unit*> vec;
    std::queue<Unit*> qCopy = q; // Create a non-const copy
    while (!qCopy.empty()) {
        vec.push_back(qCopy.front());
        qCopy.pop();
    }
    return vec;
}

void printMenu(const std::string& title, const std::vector<std::string>& options, int selected, const std::string& banner = "") {
    if (!banner.empty()) {
        std::cout << banner << "\n";
    }

    // Split title by newline into lines
    std::vector<std::string> titleLines;
    std::stringstream ss(title);
    std::string line;
    while (std::getline(ss, line)) {
        titleLines.push_back(line);
    }

    // Determine width based on the longest title or option line
    int maxTitleWidth = 0;
    for (const auto& l : titleLines)
        maxTitleWidth = std::max(maxTitleWidth, (int)l.length());

    int width = getMax2(getMaxOptionWidth(options), maxTitleWidth) + 6;

    std::string top = "╔" + repeat("═", width) + "╗";
    std::string bottom = "╚" + repeat("═", width) + "╝";

    std::cout << "\n\n";
    std::cout << "    " << top << "\n";
    for (const auto& tline : titleLines) {
        int pad = (width - tline.length()) / 2;
        std::cout << "    ║" << repeat(" ", pad) << tline
                  << repeat(" ", width - pad - tline.length()) << "║\n";
    }
    std::cout << "    ╠" << repeat("═", width) << "╣\n";

    for (int i = 0; i < options.size(); ++i) {
        std::cout << "    ║ ";
        setColor(i == selected);
        std::cout << (i == selected ? ">" : " ") << " " << options[i]
                  << repeat(" ", width - 4 - options[i].length()) << " ";
        resetColor();
        std::cout << "║\n";
    }

    std::cout << "    " << bottom << "\n";
    if (!err_msg.empty()) {
        std::cout << "System: " << err_msg << "\n";
    }
}

char getInput() {
#ifdef _WIN32
    return _getch();
#else
    char ch;
    read(STDIN_FILENO, &ch, 1);
    return ch;
#endif
}

std::vector<std::string> okayStringV = {"Okay"};
std::vector<std::string> yesNoStringV = {"Yes", "No"};

std::vector<std::string> battleOptions = {
    "1. Attack",
    "2. Use Potion",
    "3. Use Skill",
    "4. Skip Turn",
    "5. Run Away",
    "6. Check All Enemies",
    "7. M?yst#r10us_**"
};

int runDungeonRankMenu(const std::vector<std::string>& options, std::vector<std::pair<string,string>>& costs) {
    int selected = 0;

#ifndef _WIN32
    setBufferedInput(false);
#endif
std::string dungeonInfo;
    while (true) {    // Clear the screen
        #ifdef _WIN32
            system("cls");
        #else
            std::cout << "\033[2J\033[H";
        #endif
        if (selected != costs.size()) {
            dungeonInfo = "------------------------\nMin. Level to Enter: " + costs[selected].first + "\n" + 
                             "Entry Cost: " + costs[selected].second + " Gold";
        } else {
        dungeonInfo = "";
        }
        printMenu("Choose a Dungeon Rank:\n" + dungeonInfo, options, selected, IOHandler::dungeonBanner);
        
        char ch = getInput();

#ifdef _WIN32
        if (ch == -32) {
            char arrow = _getch();
            if (arrow == 72) selected = (selected - 1 + options.size()) % options.size(); // Up
            if (arrow == 80) selected = (selected + 1) % options.size(); // Down
        } else if (ch == 13) {
            break; // Enter
        }
#else
        if (ch == '\033') {
            char seq[2];
            read(STDIN_FILENO, &seq[0], 1);
            read(STDIN_FILENO, &seq[1], 1);
            if (seq[0] == '[') {
                if (seq[1] == 'A') selected = (selected - 1 + options.size()) % options.size(); // Up
                if (seq[1] == 'B') selected = (selected + 1) % options.size(); // Down
            }
        } else if (ch == '\n') {
            err_msg = "";
            break;
        }
#endif
    }

#ifndef _WIN32
    setBufferedInput(true);
    std::cout << "\033[2J\033[H";
#else
    system("cls");
    resetColor();
#endif
    err_msg = "";
    return selected;
}

int runBattleMenu(const std::vector<std::string>& options, const std::string& title = "Choose Action", Unit* unit = nullptr, const std::vector<Unit*>& targets = {}, vector<Unit*> allies = {}, vector<Unit*> enemies = {}) {
    int selected = 0;
    // string displayName;

#ifndef _WIN32
    setBufferedInput(false);
#endif
    string banner;
    if (unit == nullptr || unit->getUnitType() == "Mob") {
        banner = IOHandler::enemyTurn + "\n";
    } else if (dynamic_cast<Fighter*>(unit)) {
        banner = IOHandler::yourTurn + "\n";
    } else if (dynamic_cast<Berserker*>(unit)) {
        banner = IOHandler::yourTurn + "\n";
    } else if (dynamic_cast<Assassin*>(unit)) {
        banner = IOHandler::yourTurn + "\n";
    } else if (dynamic_cast<Mage*>(unit)) {
        banner = IOHandler::yourTurn + "\n";
    } else if (dynamic_cast<Necromancer*>(unit)) {
        banner = IOHandler::yourTurn + "\n";
    }
    while (true) {
            // Clear the screen
        #ifdef _WIN32
        system("cls");
        #else
        std::cout << "\033[2J\033[H";
        #endif
        cout << IOHandler::battleBanner << endl;
        if (targets.empty()) cout << banner << endl;
        else if (selected != targets.size()) cout << IOHandler::enemyTurn << endl;
        // if (unit != nullptr && targets.empty()) {
        //     unit->display();
        //     for (auto enemy : targets) {
        //         enemy->display();
        //     }
        // }
        // else if (selected != targets.size()) targets[selected]->display();
        displayUnits(allies, enemies);
        printMenu(title, options, selected);
        char ch = getInput();

#ifdef _WIN32
        if (ch == -32) {
            char arrow = _getch();
            if (arrow == 72) selected = (selected - 1 + options.size()) % options.size(); // Up
            if (arrow == 80) selected = (selected + 1) % options.size(); // Down
        } else if (ch == 13) {
            break; // Enter
        }
#else
        if (ch == '\033') {
            char seq[2];
            read(STDIN_FILENO, &seq[0], 1);
            read(STDIN_FILENO, &seq[1], 1);
            if (seq[0] == '[') {
                if (seq[1] == 'A') selected = (selected - 1 + options.size()) % options.size(); // Up
                if (seq[1] == 'B') selected = (selected + 1) % options.size(); // Down
            }
        } else if (ch == '\n') {
            err_msg = "";
            break;
        }
#endif
    }

#ifndef _WIN32
    setBufferedInput(true);
    std::cout << "\033[2J\033[H";
#else
    system("cls");
    resetColor();
#endif
    err_msg = "";
    return selected;
}

int runMenu(const std::vector<std::string>& options, const std::string& title = "Dungeon Menu", const std::string& banner = "") {
    int selected = 0;

#ifndef _WIN32
    setBufferedInput(false);
#endif

    while (true) {    // Clear the screen
        #ifdef _WIN32
            system("cls");
        #else
            std::cout << "\033[2J\033[H";
        #endif
        printMenu(title, options, selected, banner);
        char ch = getInput();

#ifdef _WIN32
        if (ch == -32) {
            char arrow = _getch();
            if (arrow == 72) selected = (selected - 1 + options.size()) % options.size(); // Up
            if (arrow == 80) selected = (selected + 1) % options.size(); // Down
        } else if (ch == 13) {
            break; // Enter
        }
#else
        if (ch == '\033') {
            char seq[2];
            read(STDIN_FILENO, &seq[0], 1);
            read(STDIN_FILENO, &seq[1], 1);
            if (seq[0] == '[') {
                if (seq[1] == 'A') selected = (selected - 1 + options.size()) % options.size(); // Up
                if (seq[1] == 'B') selected = (selected + 1) % options.size(); // Down
            }
        } else if (ch == '\n') {
            err_msg = "";
            break;
        }
#endif
    }

#ifndef _WIN32
    setBufferedInput(true);
    std::cout << "\033[2J\033[H";
#else
    system("cls");
    resetColor();
#endif
    err_msg = "";
    return selected;
}

void showBattleLogs(Unit* unit = nullptr) {
    battleLogs = BattleLogs::getLogs();
    while (!battleLogs.empty()) {
        runBattleMenu(okayStringV, battleLogs.front(), unit);
        battleLogs.pop();
    }
}

}
using namespace std;

const std::string IOHandler::fighter = R"ART(
    ░                                   
   ░█          ░                        
   ▒█         ░█░                       
   ▒█         ▓█▒                       
   ▒█       ███████                     
   ░█      ░███████░                    
   ░▓       ██░█▒██                     
  █ ▓       ██▒▒▓██                     
 ░▓ ▓     ▒▓▒▒░▒▒▒▒▓░                   
 ▓░ ▓    ▒▒▓██████▓▒▓██████▓░           
    ▓   ▓███████▓▓████████████▓         
    ▓   ██▓████░███████▓▓███████        
    ▓  ▓██ ███▓█████░▓████▓░█████       
   ██████▓ ███░████░████████ ████░      
    ▓░     ███░████░████████ ████░      
    ▓     ░███▓█████░██████░█████       
    ▓     ▓████░██████▒▒░▒██████▒█      
    ▓     ██████▒▓█████████████▒██▒     
    ▓     ░░▒▒▒▓▒▒░▒████████▓▓█████▒    
    ▓     ████▒█▓███▒███████████████░   
    ▓     ████░█▓███▓████████████████   
    ▓     ████░█▒████▓████████████████  
    ▓    ░████▒▓░████       ██████████▓ 
    ▓    ░███▓   ████░                  
    ▓     ███░   ▒██▓                   )ART";

const std::string IOHandler::berserker = R"ART(
        ▓█                    ██        
        ▓██                  ▓██        
        ░██                  ██▒        
         ██        ██        ██▒        
        ▒██      ░████░      ███        
        ▒██      ▒████▒      ██▓        
         ██     ████████     ██         
         ██░▒▓░██▓█░▓███░░▓░░▓█         
         ██▓█████░████░█████▒██░        
         ██▓█░ ████░ ████░▒████░        
        ░████░  ▒██████░  ░████░        
        ▓█▓  ██▓        ███  ▓█▓        
       ███ ░██▓███▓▓▓▓███▓██░ ███       
      ▓████▓█░ ▓███░░███▓ ▒█▓████▓      
     ██▒▒█████▓ ███░ ███ ▒█████▒▒██     
      █████ ███████▒▒███████ █████      
        ▒     ████████████▒    ▒        
        ▒      ▓█████████      ▒        
                 ██████░                
                  ▒██▓                  
                    ░                   )ART";

const std::string IOHandler::mage = R"ART(
        ░░                              
 ░░   ▒░░▒▓░                            
░░░░ ░█░░░░░     ░▒▒▒░    ░░            
  ░░▒▓░▓▒░░    ░▒█▒░░▓██░  ░░▒░         
   ░▓▓░▒█░░░  ░▓▓░    ░██░              
  ░░░▒█▒  ░░  ▓▒░░▓░   ▒▓░              
 ░▓▒░░█░     ▒███████▒░ ▓░              
     ░█░░░░░ ░█▒██████▓░░▓     ░▒░      
     ░█░  ░ ░░██░░███░░░▓▓░░    ▒       
     ░█░   ░█░▓░░▒▒█░░▓▒▒▓▒█      ░░    
     ░█░  ░▓▓█▒░░▒▓░░░░▒░▓▓█░   ░▒░     
    ░██▓▒▒█░ ▓▓▓▓░░░░░▒███▒░█░    ░▓▒░  
    ░██▓█░░▓░█▒ ▒▒░▒▒▒ ░▓▓▒ ░▓░   ░▒▓░  
     ░███░▓░▓█░ ▒▒  ░▒  ▒▒▓░████▒▒██░   
     ░███░▓░░█░ ▒▒  ░▒  ░▒█░▓░░ █▒▒██▓  
     ░███░▓░▒▓  ▒▒ ░▓░░░ ░█░░ ░░███▒░░  
     ░███░░█▓▒  ▒▒░▒  ░░ ░█▒  ▓░██▓░    
     ░█▓██▓░▓░░░▒▓▒░  ▒░  ▓▓█░▓░██▒     
     ░█░    █░░░      ▒▒░░▒▒░▒█▒█▓      
     ░█░   ░█░▒░░░    ▓▒░░░▓  ░▒░░      
     ░█░   ▓▓░▓░▒░    ▓░░░░█░           
     ░█░  ░█░▒▓░█░    ▓░░▒ ▓▓░          
     ░█░  ░▓░▓▒▒▓░░   ▓░░▓ ░█░          
     ░█░  ▓░░█░█▒░▒   ▓░░█░ ▓▒          
     ░█░ ▓▓░▓▒▒█ ░▓   ▓▒ ▒▓░░█░         
     ░█░░█░▒█░█░ ▒▓   ▒▓ ░█░ ▒█░        
     ░█░█▓▓█░█▓░░█▒   ░█░ ░█▒▓█▒        
      ▒░  ░░▓████████████▓▒░           )ART";


 const std::string IOHandler::necromancer = R"ART(
███████████████████████████████▓▒▒▒▒████
█████████████▓▒░░░▒▓████████▓░▓█████▓░▓█
██████████░ ▓██  ████▒ ▓████▒▓█▓███▓██ █
████████░▒███████████░░▓ ▓██▒░ █░░░▓░░░█
███████ █████▓░░▓██████░░▒░█▒▓██░ ░▓█▓░█
██████ ████▒░▓█░░░▓█████▓▓▒▒█▒░▓ ░░▒░▒██
█████▓▒███▓▒░░▓████░ ▒████▓░██▓ ▓▓▓░▒███
█████▒▒██ ░▓██████████ ░ █▓░████ █▒▒████
█████▒▒█░▒▒▒██████████ █ █▓░████ █▒▒████
█████▒▒█░▒▓▒█████████▓░█ █▓░████ █▒▒████
█████▒▒█░▓█▒▒███████▓░██ █▓░████ █▒▒████
█████░▓█░▓██▓░▒███▓ ▒███ ██▒▓███ █▒▒████
███▒░███░▓███░▓█▓█▓▒████ ███▒ ██ █▒▒████
██▒▓████░▓███░▓████▒████ █████ █ █▒▒████
██ ▒██▒░░▓███░ ▒▒▒░░████ ▓░███ ▒ █▒▒████
██░▒░▒██ ▓███░▓████▒████ ▒█▓░▒ ▓ █▒▒████
███░▓███░▓███░▓████▒████ ████░▒█ █▒▒████
███▒ ░██░▓███░▓████▒████ ██▓  ██ █▒▒████
████▒░░ ░▒███░▓████▒████ ▒ ░░███ █▒▒████
███████▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓█████▒▒▒█████)ART";

const std::string IOHandler::assassin = R"ART(
                 ▒██▓░                  
   ░█          ████████▓                
     █        ██████████▒      ▓█░      
     █▓▒     ░███▓███████     ░█░       
     █  █░   ▓██▓████████    ░██▒       
     ▒▒  ░▓  ▒█▓█████████   ░▓█▒        
      █░   ▓▒ █ ▒▓███▓ ▒█  ███          
       █     ▓█▒███████▒▓▒▓██░          
       ░█  ██ ▓████████▓▒░█▒            
         ░████▒░███████ ████▓           
         ███████░░███ ███████░          
         ███▓█████░█▓████▒███▓          
        ░███░███░░███ ███▒████          
        ▒▒▒▓ ▓ ▓███████░▒░▒▓▓▓          
        ████░▒▓▓▓▓▓▓█▓▓▓▓░████▓         
        ████░████████████▒████▓         
        ████▒████████████▓████▓         
        ████▓█████▒ ██████████▒         
         ▒▒░▒█████░ ██████ ▒▓▓██░       
            ▓█████  ▒█████       ░▒         
)ART";
const std::string IOHandler::dungeonBanner = R"ART( ██████████                                                              
░░███░░░░███                                                             
 ░███   ░░███ █████ ████ ████████    ███████  ██████   ██████  ████████  
 ░███    ░███░░███ ░███ ░░███░░███  ███░░███ ███░░███ ███░░███░░███░░███ 
 ░███    ░███ ░███ ░███  ░███ ░███ ░███ ░███░███████ ░███ ░███ ░███ ░███ 
 ░███    ███  ░███ ░███  ░███ ░███ ░███ ░███░███░░░  ░███ ░███ ░███ ░███ 
 ██████████   ░░████████ ████ █████░░███████░░██████ ░░██████  ████ █████
░░░░░░░░░░     ░░░░░░░░ ░░░░ ░░░░░  ░░░░░███ ░░░░░░   ░░░░░░  ░░░░ ░░░░░ 
                                    ███ ░███                             
                                   ░░██████                              
                                    ░░░░░░                               )ART";

const std::string IOHandler::battleBanner = R"ART( ███████████             █████     █████    ████          
░░███░░░░░███           ░░███     ░░███    ░░███          
 ░███    ░███  ██████   ███████   ███████   ░███   ██████ 
 ░██████████  ░░░░░███ ░░░███░   ░░░███░    ░███  ███░░███
 ░███░░░░░███  ███████   ░███      ░███     ░███ ░███████ 
 ░███    ░███ ███░░███   ░███ ███  ░███ ███ ░███ ░███░░░  
 ███████████ ░░████████  ░░█████   ░░█████  █████░░██████ 
░░░░░░░░░░░   ░░░░░░░░    ░░░░░     ░░░░░  ░░░░░  ░░░░░░  
                                                          
                                                          
)ART";

const std::string IOHandler::enemyTurn = R"ART(
╦ ╦╔═╗╦ ╦╦═╗  ╔╦╗╦ ╦╦═╗╔╗╔
╚╦╝║ ║║ ║╠╦╝   ║ ║ ║╠╦╝║║║
 ╩ ╚═╝╚═╝╩╚═   ╩ ╚═╝╩╚═╝╚╝
 )ART";

const std::string IOHandler::yourTurn = R"ART(
╔═╗╔╗╔╔═╗╔╦╗╦ ╦  ╔╦╗╦ ╦╦═╗╔╗╔
║╣ ║║║║╣ ║║║╚╦╝   ║ ║ ║╠╦╝║║║
╚═╝╝╚╝╚═╝╩ ╩ ╩    ╩ ╚═╝╩╚═╝╚╝
)ART";

const std::string IOHandler::shopBanner = R"ART(███████╗██╗  ██╗ ██████╗ ██████╗ 
██╔════╝██║  ██║██╔═══██╗██╔══██╗
███████╗███████║██║   ██║██████╔╝
╚════██║██╔══██║██║   ██║██╔═══╝ 
███████║██║  ██║╚██████╔╝██║     
╚══════╝╚═╝  ╚═╝ ╚═════╝ ╚═╝     
)ART";
const std::string IOHandler::skillBanner = R"ART(███████╗██╗  ██╗██╗██╗     ██╗     
██╔════╝██║ ██╔╝██║██║     ██║     
███████╗█████╔╝ ██║██║     ██║     
╚════██║██╔═██╗ ██║██║     ██║     
███████║██║  ██╗██║███████╗███████╗
╚══════╝╚═╝  ╚═╝╚═╝╚══════╝╚══════╝
)ART";
const std::string IOHandler::inventoryBanner = R"ART(██╗███╗   ██╗██╗   ██╗███████╗███╗   ██╗████████╗ ██████╗ ██████╗ ██╗   ██╗
██║████╗  ██║██║   ██║██╔════╝████╗  ██║╚══██╔══╝██╔═══██╗██╔══██╗╚██╗ ██╔╝
██║██╔██╗ ██║██║   ██║█████╗  ██╔██╗ ██║   ██║   ██║   ██║██████╔╝ ╚████╔╝ 
██║██║╚██╗██║╚██╗ ██╔╝██╔══╝  ██║╚██╗██║   ██║   ██║   ██║██╔══██╗  ╚██╔╝  
██║██║ ╚████║ ╚████╔╝ ███████╗██║ ╚████║   ██║   ╚██████╔╝██║  ██║   ██║   
╚═╝╚═╝  ╚═══╝  ╚═══╝  ╚══════╝╚═╝  ╚═══╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝   ╚═╝   
)ART";
const std::string IOHandler::saveBanner = R"ART(███████╗ █████╗ ██╗   ██╗███████╗
██╔════╝██╔══██╗██║   ██║██╔════╝
███████╗███████║██║   ██║█████╗  
╚════██║██╔══██║╚██╗ ██╔╝██╔══╝  
███████║██║  ██║ ╚████╔╝ ███████╗
╚══════╝╚═╝  ╚═╝  ╚═══╝  ╚══════╝
)ART";

void IOHandler::showMessage(const std::string& msg) {
    std::cout << msg << std::endl;
}

const std::string IOHandler::musuh = R"ART(                       
  ░        ░                       ░   ░ ░░ ░                           ░░ ░░    
                  ░                    ░▒░        ░        ░ ░    ░              
      ░          ░░   ░       ░░░░░▒▒▒▒▒▓▒▒▒░░        ░      ░  ░      ░         
    ░ ░ ░     ▓▒░░▒▒▒░░░         ░▒▓▓▓▓▓▓▓▓▓▓▓▒░  ░  ░░  ░░░░░░░░▒▒     ░      ░ 
             ▒▓▓▓▒▓▒▒░░░░░░      ░ ░▒▓▓▓▓▓▓▓▒  ░       ░░ ░░▒▒▒▓▒▓▓░       ░     
  ░         ░▓▓▓▓▒░░       ░░░ ░░░░░▒▓▓███▓▓▒░░░░░ ░   ░     ░░░▒▓▓▒       ░     
         ░  ▓▓▓▓▓▒▒░░▒▒▓▓█████▒░░▒▒▒▓▓██████▓▒▒░░░▓█████▓▒▒░░░▒▒▒▓▓▓▒            
  ░ ░  ░ ░░▓█████▓▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓████████▓▓▒▒▒▒▒▒▓▓▓▒▒▒░▒▒▒▓▓█████▒           
 ░       ░▓██████████████████████████████████████████████████████████▓░         ░
          ▒██████████████████████████████████████████████████████████▒░ ░   ░    
   ░   ░  ░▓████████████████████████████████████████████████████████▓░ ░         
           ▒▓██████████████████████████████████████████████████████▓▒░  ░  ░     
   ░       ░▒▓████████████████████████████████████████████████████▓▒░            
            ░▒▓██████████████████████████████████████████████████▓▒░         ░   
      ░      ░▒▓▓▓█████████████▓▒░░▒▓▓▓▓▓▓▓▓▓▒▒▒▓██████████████▓▒░░      ░       
         ░    ░░▒▓████████████▓▒  ░░▒▒░   ░░░░   ▒▓███████████▓▒░░   ░ ░         
                ░▒▓▓████████████████████████████████████████▓▓▒░░    ░░          
              ░  ░▒▒▓▓███████████████████████████████████▓▓▓▒▒░            ░     
        ░          ░▒▒▓▓▓▓▓▓█████████████████████████▓▓▒▒▒▒▒░░                   
                    ░░▒▒▒▒▒▒▒▒▒░░  ░░░░░░░░░░░░░░▒▒▒▒▒▒▒▒▒▒░   ░ ░       ░       
   ░       ░          ░░░░░░░  ░  ░                   ░░░░░             ░        
             ░     ░  ░░▒▒▒▒░░  ░▒▒▒▒▒▒▒▒▒▒▒▒▓▓▒ ░  ░▒▒▒░░           ░  ░        
   ░                   ░░▒▒▒▒░░      ░      ░     ░░▒▒▒▒░░   ░    ░     ░        
    ░ ░       ░  ░      ░░▒▒▒▒▒▒░               ░░▒▒▒▒▒▒░░                   ░   
                 ░    ░  ░░▒▒▓▓▓▓▓▒▒▒░░▒▒▒░░▒▒▒▒▓▓▓▓▓▒▒▒░      ░         ░       
      ░   ░                ░▒▓▓▓▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓▓▒▒▒▒░░         ░ ░             )ART";


const std::string IOHandler::bayuSangPahlawan = R"ART(
▓█████████████████████████████████████████▒▒▓▓▓▓▓▒░░░░░░░░▓█████████████████████████████████████████
▓█████████████████████████████████████████▒░░░▒▓▓░░░░░░░▒░░░▓█▓▓██████████████▒███▓███████████▓█████
██████████████████████████████████████████▓░░▒▓▒░░░░░▒▓▒▒▒░░░░░░░██████████████▓████████████████████
████████████████████████████████████████████▓▓▒▓▓▓▓▒▓▓▓▒▒░░░░░▒▒░▒██████████████████████████████████
████████████████████████████████████████████░▒▒░▓░▒░░░▒▒░▓▒░░▓▓▓▓▒██████████████████████████████████
███████████████████████████████████████████▓░▒▒▒▒░░░░▒▓▓▓▒▒▓▒▓▓█████████████████████████████████████
████▓▓█████████████████████████████████████▓░▒▒▓▓▓▓▒▒░▒▓▒░▒▓▒▒▓██████████████▓█▓█▓██▓██████████▓████
███████████████████████████████████████████▓▒▒▒▒░▒▓▒▓░░▒▓▓▒▓▒▓▓█████████████████████████████▒█▓█████
████████████████████████████████████████████▒▒▒▒▒░▒▓▒░░ ░░░▒▓▓████████████████████████▓▓▓▓▓░▒███████
██████████████████████████████████████████████▒▒▒▒▒▒▒▒░░░▒▒▓█████████▓▒█████████████████████▓███████
███████████████████████████████████████████▓▓█▒▒▒▓▓▓▒░░░▒▒▓████████▓█▓▒▓██▒▓███▓██▓█████▒▓██████████
███████████████████████████████████████████▓█▓░░▒▓▓▓▓▒▒▒▒████████████▓▓██████▓██▓███████████████████
▓████████████████████████████████████████▓█▒░░▒▒░▒▒▒▒▒▒▒▒▒▒█▓██▓██▓██████████▓██████████████████████
██████████████████████████████████████▓░░░░  ▒█▒▓▓▓▓▒░▒▒░░░▒▓█████▓░▓███████████████████▓███████████
███████████████▓█████████████████▓░   ░░░ ░░░░▒░▓▓▓▓▒▒░░░░░▒░▒▓██▓▒▓█▓▓▓▓▓█████▓▓█▒██▓▓░░███████████
████████████████████████████████   ░     ░░░░░░ ░░▒▒░░░░░░░▒░░░░░░█▒██▓▓▓░░██████▒▒██▓▒▒░▒▓██▓█████▓
██████▓▓██████▓▓███████████████░  ░▒░░░░▒▒▒░░       ░░░░░░░▒▓▒░░░░█▓▓▓███▓▒▒██▓▒▓██████▓█▓███▓██████
▓▓██▓████████▓▒███████████████▓   ░░░░      ░▓▒  ░▒▓▒▓▓▓▒░░░░░ ░░░▒████████░███▒▓███████████████████
▓▓▓▓▓▓███████░▒▓██████████████▒ ░░░░░     ░░░░░░▒▒▒▒░░░    ░░░░░░░░▓███████▓████▓██▓▓██████▒███████▓
▓░▒▓▓▓▓▓██████████████████████░░░░░░░   ░▒░ ░░  ░░░░░░░░░  ░░░░░░░▒▓▓███████████████▓▓▓█████████████
▓▒▒░░░▓██████████████████████▒   ░░░░  ░▒░      ░░░  ░░░   ░░░░░░░░▒█▓▓███▒▒▓███████████░▒▒█████████
▓▓▓▒░░▓▓█████████████████████░  ░░░░░ ░▒              ░░░  ░░░░░░░░░▒░█▒▒▒▓████████▒▒▓▓▒▒▒ ▓█████▓██
▓▓▓▒▒▓▓▓▓▓██████████████████▒   ░░░░ ░▒               ░ ░  ░░░░░░░░░▓▓▓▓▒░▒▓▒▒█████▓▒░▓░▒▒██████████
▒▓▓▓▓▒▒▓▓▓█████████████████▓░░░░░░░░░░░░  ░ ░░▒▒▒▒░░  ░ ░░ ░░░░░░░▒░▓█▓▒▓░▒░░░▓█▓████▒░▒▒▒████████▓▒
  ░░▒▒▓▓▓▓▓▓███████████████░   ░ ░░░▒░░░░░░              ░░░░░░░░░▒░▓▓▓▓░▓▓▓▓▒▒█████▓▒▒▓░██████████▓
░░░░░▒▒▒▒░▒▒▓█████████████▒  ░░░░░░░░░░░░░░    ░░      ░ ░░░░░░░░▒▒░▒▓▓▓▓▒░▒▓▓▓▓█████▓▓██████▒░▒█▓██
▒▒░     ░▒░▒▒████████████▒       ░ ░░░░░░░░░░░░░░    ░ ░░░░░░░░░░▒▒▒░▓█▓▓▒▒▒▒▓▓▓█████▓▓████▓▓▓▓█████
▒▒▒▒░▒▒▒▒▓▒▓▒████████████░         ░░░░░░░░░▒░        ░░  ░░░░░░░▒░▒░▓▓▒▒▒▒▓▓▓▓▓█████▓████████████▓▓
██▓▓▓▓▒▒▒▒▒▒█████████████░          ░░░░░░░ ░░░░░░░   ░░░ ░░░░░░░▒░▒░▒▓▒▒▒▒▓▓▓▒▓▓███████████▓░   ░▓▒
█▓█████▓▓▓▓▓████████▓████▓░  ░░     ░▒▓▒▒░          ░▒▒▒▒░░░░░░░░▒░▒░▒▓▓▓▓▓██▓▓▓▓▓████████▓░     ░░▒
█████████░░▓███████████████░ ░  ░░░░▒▒▒▒▒▒░░░░     ░▒░░░░░░░░░░░░▒░▒░▒▒▒▓▓▓██▓▓░▒▒▓████████▓▒    ▒▒▓
▓███████▓░▒██████████▓█████░░ ░░░▒▒▒▒▒▒▒▒▒░░░░░░░░░▒░░░░▒▒░░░░░░░░░▒░▒██▓▓▓▓▓▓▒   ░▒████▓▓█░▒░     ░
▓███████▒█████████████████▓░ ░░░▓██▓▒▒▒░▒▓░▒░░░░░░░░░░▒██▒░░░░░░░░▒▒░░▒▒░▒▓▒░░▒▒░░░████▓▓▒▒░░░░ ░  ░
█████▓█▓▓▓████████████████▒░░░░██▓▒▓▒▓▒▓▒▒▒░▒░░▒▒░░░░▓█▒▓░░░░░░░░░▒▒░░▓█░▒▒░░░░▒▓▒█████▒░░░░░░░░░ ░░
██████████████████████████░░░░░▓▓▒░▓█▓▓▒▓▒▒░▒▒▒░░░░░▒▒▒▒▒░░░░░░░░░▒░░░█▓░▒██▓▒░░▒▓██████▒░▒▒▓▓▓▒▒▒▒▓
██████████████▓██████████▒░░░ ░▒█▒░▓▓▓▓██▓░░░▒░░▒░░░░░░▒▓░░░░░░░░░▒▒░░█▓▓█▒▒▒▒░░▒████▓▒▒▓▒▒▒▒▒▒▒████
████▓██████████▓█████████░░░░ ░▒█▒░▒▒░▓▓▒▒░░░▒▒▓▒░▒▒▒▒▒▓▒░ ░░░░░░░▒▒░░░░░░░  ░ ░████▓    ░▓███▓▓█▓▒█
█████▓██████▓▓▓▓▓███████▓░░░  ░▓█░░▒▓▓▓▒▒▒░░░░▒▒▒▓▒░░▒▒▒▒  ░░░░░░░▒▒░░░▒▒▒▒░░░▒█████▒░░▒▒▒██████████
███████████▓███████████▓░░░  ░░▓▓░▒▒▒▓▒▒▒▒░░░░░░░▒▒▒▒▒▒▓░  ░░░░░░░▒▒░░▒▓▓▓██████████▓▓▓▒▓▓▓▓▓▓▓▓▓███
███▓▓██████▓▓██████████▓░░░  ░▒▓▓░░▒░░▒▒▒▒░░░░░░░░░▒▓▒▒▓░  ░░░░░░░▒▒░░▒██████████████████▓▓▓▓▒▓▓▓▓▓▓
▓▓▓▓▓▓▓████████████████▒░    ░▒▓▓░▒▒▒░▒▒▒▒░░░░░░░░░░  ▒▒   ░░░░░░░▒▒░░░███████████████▓▓▓▓▒▒▒▒▒▒▒▒▓▓
███████████████████████░     ░▒▓▓░░░░░░░░░░░░░░░░░░░░░░░  ░░░░░░░▒▒▒░░░█▓█▓██████████████▓▓▒▒▒▒▒▒▒▒▒
█████████████████████▓▒░    ░▒▒▓▓░░░░░░░░░░░░░░░░░░░░▒▒░░░ ░░░░░░░▒▒░░░██████████████████▓▓▓▓▓▓▓▓▓▓▒
██████████████████████░░    ░▒▒▓▓░▒▒░░▒▒░░░▒▒░░░░░▒░░▒░▒░░░░░░░░░▒▒▒░░░███▓██████████████▓▓▓▓▓▓▒▒▒▒▒
████▓▓███████████████▓░░   ░░▒▒▓▓░▒▒▒▒▒▒▒░░░░░░▒▒▒░░░░░▒░░░░░░░░░▒▒▒░░░▓█████████▓▓▓▓▓▒▒▒▒▓▒▓▒▓▒░▒▒▒
████████████████████▓▒░░   ░░▒▒▒▒▒▒▒▒▒▒▒░░░░░▒░░░░░░  ░░    ░░░░░▒▒▒░░░▓██▓████▓█▓▓▓▓▓▓▓▒▒▒▒▒▓▓▒▒▒▒▒
█████████████████████░░    ░▒▒▒▒▒▒▒▒▒▒▒▒░░░░░░░░░▒▒░  ░     ░░░░░▒▒▒░░░▓█▓▓▓▓███▓▓▓▓▓▓▒▒▒▓▒▒▒▒▓▒▒▒▒▒
████████████▓▓█▓██▓█▓░    ░░▒▒▒▒░▒▒▒▒▒▒▓░░░░░▒▒▒▒▒▒▒▒░░        ░░▒▒▒░░░▒▒▒▓▓███▓▓▓▓▓▒▒▒▓▓▒▒▒▓▓▒▒▒▒▓▓
████████████████████▒     ░░▒▒▒▒░▒▒▒▒▒▒▒░░░░░░░▓▓▓▒▒▓▓░       ░░░▒▒▒░░░▒▓▓▓▓▓▓▓▓▓▓▓▓▓▒▓▓▒▓▓▓▓▓▓▓▓██▓
▓██▓▓████▓▓████████▓░     ░▒▒▒▒▒░░▒▒▒▒▒▒░░░░░░░▒▒▒▓▓▓▓░        ░░▒▒▒░░░▒▓▓▓▓██▓▓▓▒▒▒▒▒▒▒▒░▒▓▓▓▓▓██▓▓
█▓███▓▓▓███████████▒      ░▒▒▒▒▒░░▒▒▒▒▒▒░░░░░░░▒▒▒▒▒▓▒░        ░░▒▒▒░░░░▓▓████▓▓▓▓▓▒▒▒▒▒▒▒░░░▒▒▓██▓█
█████▓█████████████░░    ░░▒▒▒▒░░░▒▒▒▒▒▒░░░░░░░▒▒▓▒▓▓▒          ░▒▒▒░░░░███████▓▓▓▓▓▓▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒
▓▓▓▒▓▓▓▓▓▓██▓█████▓░░    ░░▒▒▒░░░░▒▒▒▒▒▓░░░░░░░▓▒▒▓▒▓▒          ░▒▒▒░░░░███████▓▓▓▓▓▓▓▓▓▒▒▒▒▓█▓▒▓▓▒▒
▓▒▓▓▓▓▓▓▓▓▒▓████▓▓▒      ░▒▒▒▒░░░░▒▒▒▒▓▓░░░░░░▓░▒▓▓▓█░          ░▒▒▒░░░░▓██████▓▓▓▓▓▓▓▓▓▓▓▓▓███▓▓▓▓▓
▒▒▒▓▓▓█▓▓▓█████▓██░     ░░▒▒▒▒░░░░▒▒▒▒██░░░░░░░░░▓█▓▓░         ░░▒▒▒░░░░▓██████▓▓▓▓▓▓▓▓▓▓▓▓▓███▓▓▓▓▓
▓▓██▓▓▓▓▓█▓▓▓▓▓█▓▓░     ░░▒▒▒▒░░░░▒▒▒▓██░░░░░░░░░▓█▓▒░          ░▒▒▒░░░░▓▓████▓▓▓▓▓▓▓▓▓▓▓▓▓███▓▓████
██▓▓▓▓▓▓█▓▓▓▓▓▓▓▓░      ░░▒▒▒▒░░░░▒▒▒█▓▒░░░░░░░░░▓▓▓▒░          ░▒▒░░░░░▒▓▓▓▓██▓▓▓▓▓▓▓▓████████▓████
██▓▓██▓▓▓▓▓████▒▒░     ░░░▒▒▒░░░░░▒▒▒███░░░░░░░░░▒▒▒▒          ░░░▒░░░░░▒▓▓▓▓▓▓▓▓███████████████████
██▓▓▓▓▒▓▓▓▓▓▓▒▓▓▒      ░░▒▒▒▒░░░░░▒▒▓▓▓▓░░░░░░░░░▒▓▓░          ░░░▒░░░░░▒▒▒▓▓▓▓▓▓▓██████████████████
██▓▓▓▓▓▓▓▓▓█▓██▓▒      ░░▒▒▒▒░░░░░▒▒▓▓▓▓░░░░░░░░░▓▓▓░          ░░░▒░░░░░▒▓▓▓▓▓▓▓▓▓██████████████████
▓▓▓▓▓▓▓▓▓█▓▓██▓▓░     ░░░▒▒▒▒░░░░░▒▓█▓▓▓░░░░░░░░░▒▓▓░          ░░░▒░░░░░▒▓▓▓▓▓▓▓████████████████████
▓▓▓▓▓▓█▓█████▓▓▒      ░░▒▒▒▒▒▒░░░░▒▓▓█▓▓░░░░░░░░░▓▓▓░          ░░░▒░░░░░▒▓▓▓▓▓▓▓▓▓▓█████████████████
▓▓▓▓▓▓▓███▓▒▓▒▒░░     ░░▒▒▒▒▒▒▒▒░░▒▓▓▓▓▓░░░░░░░░░▓█▒           ░░░▒░░░░░░▓▓▓▓▓▓▓▓▓▓█▓▓██████████████
)ART";

const std::string IOHandler::title = R"( 
██████╗  █████╗ ██╗   ██╗██╗   ██╗    ███████╗ █████╗ ███╗   ██╗ ██████╗     ██████╗  █████╗ ██╗  ██╗██╗      █████╗ ██╗    ██╗ █████╗ ███╗   ██╗
██╔══██╗██╔══██╗╚██╗ ██╔╝██║   ██║    ██╔════╝██╔══██╗████╗  ██║██╔════╝     ██╔══██╗██╔══██╗██║  ██║██║     ██╔══██╗██║    ██║██╔══██╗████╗  ██║
██████╔╝███████║ ╚████╔╝ ██║   ██║    ███████╗███████║██╔██╗ ██║██║  ███╗    ██████╔╝███████║███████║██║     ███████║██║ █╗ ██║███████║██╔██╗ ██║
██╔══██╗██╔══██║  ╚██╔╝  ██║   ██║    ╚════██║██╔══██║██║╚██╗██║██║   ██║    ██╔═══╝ ██╔══██║██╔══██║██║     ██╔══██║██║███╗██║██╔══██║██║╚██╗██║
██████╔╝██║  ██║   ██║   ╚██████╔╝    ███████║██║  ██║██║ ╚████║╚██████╔╝    ██║     ██║  ██║██║  ██║███████╗██║  ██║╚███╔███╔╝██║  ██║██║ ╚████║
╚═════╝ ╚═╝  ╚═╝   ╚═╝    ╚═════╝     ╚══════╝╚═╝  ╚═╝╚═╝  ╚═══╝ ╚═════╝     ╚═╝     ╚═╝  ╚═╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝ ╚══╝╚══╝ ╚═╝  ╚═╝╚═╝  ╚═══╝
)";

const std::string IOHandler::newCharacter = R"( 
 ██████╗██████╗ ███████╗ █████╗ ████████╗███████╗    ███╗   ██╗███████╗██╗    ██╗     ██████╗██╗  ██╗ █████╗ ██████╗  █████╗  ██████╗████████╗███████╗██████╗ 
██╔════╝██╔══██╗██╔════╝██╔══██╗╚══██╔══╝██╔════╝    ████╗  ██║██╔════╝██║    ██║    ██╔════╝██║  ██║██╔══██╗██╔══██╗██╔══██╗██╔════╝╚══██╔══╝██╔════╝██╔══██╗
██║     ██████╔╝█████╗  ███████║   ██║   █████╗      ██╔██╗ ██║█████╗  ██║ █╗ ██║    ██║     ███████║███████║██████╔╝███████║██║        ██║   █████╗  ██████╔╝
██║     ██╔══██╗██╔══╝  ██╔══██║   ██║   ██╔══╝      ██║╚██╗██║██╔══╝  ██║███╗██║    ██║     ██╔══██║██╔══██║██╔══██╗██╔══██║██║        ██║   ██╔══╝  ██╔══██╗
╚██████╗██║  ██║███████╗██║  ██║   ██║   ███████╗    ██║ ╚████║███████╗╚███╔███╔╝    ╚██████╗██║  ██║██║  ██║██║  ██║██║  ██║╚██████╗   ██║   ███████╗██║  ██║
 ╚═════╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝   ╚═╝   ╚══════╝    ╚═╝  ╚═══╝╚══════╝ ╚══╝╚══╝      ╚═════╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝   ╚═╝   ╚══════╝╚═╝  ╚═╝
)";

const std::string IOHandler::character = R"(
 ██████╗██╗  ██╗ █████╗ ██████╗  █████╗  ██████╗████████╗███████╗██████╗ 
██╔════╝██║  ██║██╔══██╗██╔══██╗██╔══██╗██╔════╝╚══██╔══╝██╔════╝██╔══██╗
██║     ███████║███████║██████╔╝███████║██║        ██║   █████╗  ██████╔╝
██║     ██╔══██║██╔══██║██╔══██╗██╔══██║██║        ██║   ██╔══╝  ██╔══██╗
╚██████╗██║  ██║██║  ██║██║  ██║██║  ██║╚██████╗   ██║   ███████╗██║  ██║
 ╚═════╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝   ╚═╝   ╚══════╝╚═╝  ╚═╝
)";

const std::string IOHandler::skill = R"(
███████╗██╗  ██╗██╗██╗     ██╗     
██╔════╝██║ ██╔╝██║██║     ██║     
███████╗█████╔╝ ██║██║     ██║     
╚════██║██╔═██╗ ██║██║     ██║     
███████║██║  ██╗██║███████╗███████╗
╚══════╝╚═╝  ╚═╝╚═╝╚══════╝╚══════╝
)";

const std::string IOHandler::berkah = R"(
██████╗ ███████╗██████╗ ██╗  ██╗ █████╗ ██╗  ██╗    ██████╗  █████╗ ██╗   ██╗██╗   ██╗
██╔══██╗██╔════╝██╔══██╗██║ ██╔╝██╔══██╗██║  ██║    ██╔══██╗██╔══██╗╚██╗ ██╔╝██║   ██║
██████╔╝█████╗  ██████╔╝█████╔╝ ███████║███████║    ██████╔╝███████║ ╚████╔╝ ██║   ██║
██╔══██╗██╔══╝  ██╔══██╗██╔═██╗ ██╔══██║██╔══██║    ██╔══██╗██╔══██║  ╚██╔╝  ██║   ██║
██████╔╝███████╗██║  ██║██║  ██╗██║  ██║██║  ██║    ██████╔╝██║  ██║   ██║   ╚██████╔╝
╚═════╝ ╚══════╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝    ╚═════╝ ╚═╝  ╚═╝   ╚═╝    ╚═════╝ 

╦┌┐┌┌─┐┌─┐┌┬┐┬  ┌─┐┬ ┬  ╔═╗┌─┐┬─┐┬┌─┌─┐┌┬┐┌─┐┌─┐┌┐┌  ╔╗ ┌─┐┬ ┬┬ ┬  ╔═╗┌─┐┌┐┌┌─┐  ╔═╗┌─┐┬ ┬┬  ┌─┐┬ ┬┌─┐┌┐┌
║││││ ┬├─┤ │ │  ├─┤├─┤  ╠═╝├┤ ├┬┘├┴┐├─┤ │ ├─┤├─┤│││  ╠╩╗├─┤└┬┘│ │  ╚═╗├─┤││││ ┬  ╠═╝├─┤├─┤│  ├─┤│││├─┤│││
╩┘└┘└─┘┴ ┴ ┴ ┴─┘┴ ┴┴ ┴  ╩  └─┘┴└─┴ ┴┴ ┴ ┴ ┴ ┴┴ ┴┘└┘  ╚═╝┴ ┴ ┴ └─┘  ╚═╝┴ ┴┘└┘└─┘  ╩  ┴ ┴┴ ┴┴─┘┴ ┴└┴┘┴ ┴┘└┘

)";

const std::string IOHandler::lore = R"(Dunia kini dihantui oleh gate-gate yang muncul di Ketalen, Fajar sang Pecundang melarikan diri dan tidak mau melindungi kota. Kini tersisa Bayu seorang diri berusaha melindungi warga Rohingya. Bayu harus mencegah terjadinya dungeon break agar kota tidak dipenuhi seisi monster. Oleh karena itu, Bayu harus memasuki satu per satu dungeon yang muncul serta menghabisi seluruh musuh di dalamnya. Kisah Bayu sang Pahlawan dimulai di sini!)";

const std::string IOHandler::exitScreen = R"(
  ________                        ______                       
 /  _____/_____    _____   ____   \_____  \___  __ ___________ 
/   \  ___\__  \  /     \_/ __ \   /   |   \  \/ // __ \_  __ \
\    \_\  \/ __ \|  Y Y  \  ___/  /    |    \   /\  ___/|  | \/
 \______  (____  /__|_|  /\___  > \_______  /\_/  \___  >__|   
        \/     \/      \/     \/          \/          \/       

               Thank you for playing Bayu Sang Pahlawan!
                      See you again, Hero...
)";

void printWelcome() {
cout << "  ██╗  ██╗██╗███████╗ █████╗ ██╗  ██╗    ██████╗  █████╗ ██╗  ██╗██╗      █████╗ ██╗    ██╗ █████╗ ███╗   ██╗    ██████╗  █████╗ ██╗   ██╗██╗   ██╗" << endl;
cout << "  ██║ ██╔╝██║██╔════╝██╔══██╗██║  ██║    ██╔══██╗██╔══██╗██║  ██║██║     ██╔══██╗██║    ██║██╔══██╗████╗  ██║    ██╔══██╗██╔══██╗╚██╗ ██╔╝██║   ██║" << endl;
cout << "  █████╔╝ ██║███████╗███████║███████║    ██████╔╝███████║███████║██║     ███████║██║ █╗ ██║███████║██╔██╗ ██║    ██████╔╝███████║ ╚████╔╝ ██║   ██║" << endl;
cout << "  ██╔═██╗ ██║╚════██║██╔══██║██╔══██║    ██╔═══╝ ██╔══██║██╔══██║██║     ██╔══██║██║███╗██║██╔══██║██║╚██╗██║    ██╔══██╗██╔══██║  ╚██╔╝  ██║   ██║" << endl;
cout << "  ██║  ██╗██║███████║██║  ██║██║  ██║    ██║     ██║  ██║██║  ██║███████╗██║  ██║╚███╔███╔╝██║  ██║██║ ╚████║    ██████╔╝██║  ██║   ██║   ╚██████╔╝" << endl;
cout << "  ╚═╝  ╚═╝╚═╝╚══════╝╚═╝  ╚═╝╚═╝  ╚═╝    ╚═╝     ╚═╝  ╚═╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝ ╚══╝╚══╝ ╚═╝  ╚═╝╚═╝  ╚═══╝    ╚═════╝ ╚═╝  ╚═╝   ╚═╝    ╚═════╝ " << endl << endl;
cout << "                           ╔═╗┬┌─┌─┐┬  ╦ ╦┌─┐┬─┐┌─┐┬┬┌─  ╔╗ ┌─┐┬ ┬┬ ┬  ╔╦╗┌─┐┌┬┐┌┐ ┌─┐┬─┐┌─┐┌┐┌┌┬┐┌─┐┌─┐  ╔═╗┌─┐┌┬┐┌─┐" << endl;
cout << "                           ╠═╣├┴┐└─┐│  ╠═╣├┤ ├┬┘│ ││├┴┐  ╠╩╗├─┤└┬┘│ │  ║║║├┤ │││├┴┐├┤ ├┬┘├─┤│││ │ ├─┤└─┐  ║ ╦├─┤ │ ├┤ "<< endl;
cout << "                           ╩ ╩┴ ┴└─┘┴  ╩ ╩└─┘┴└─└─┘┴┴ ┴  ╚═╝┴ ┴ ┴ └─┘  ╩ ╩└─┘┴ ┴└─┘└─┘┴└─┴ ┴┘└┘ ┴ ┴ ┴└─┘  ╚═╝┴ ┴ ┴ └─┘" << endl << endl << endl;

cout << "> Press Enter to Start the Game" << endl;

}

void showMenu() {
  std::cout << R"(
    ╔════════════════════════════════╗
    ║             ACTION             ║
    ╠════════════════════════════════╣
    ║  1. New Game                   ║
    ║  2. Load Game                  ║
    ║  3. Exit                       ║
    ╠════════════════════════════════╣
    ║ >                              ║
    ╚════════════════════════════════╝
  )";
  std::cout << "\033[2A";
  std::cout << "\033[6C";
}

bool IOHandler::characterConfirmation(Character* character) {
  std::string name = character->getName();
  std::string type = character->getCharacterType(); // Assuming getTypeID() returns an integer representing the type
  std::string style;
  if (type == "Assassin") {
      style = IOHandler::assassin;
  } else if (type == "Berserker") {
      style = IOHandler::berserker;
  } else if (type == "Fighter") {
      style = IOHandler::fighter;
  } else if (type == "Mage") {
      style = IOHandler::mage;
  } else {
      style = IOHandler::necromancer;
  }
  int level = character->getLevel();
  int hp = character->getMaxHealth().calculateValue();
  int mana = character->getMaxMana().calculateValue();
  int strength = character->getStats().getStrength().calculateValue();
  int agility = character->getStats().getAgility().calculateValue();
  int intelligence = character->getStats().getIntelligence().calculateValue();

  std::string title = "======[Confirmation (Y/N)]=======";
  std::string namaLine          = "Nama          : " + name;
  std::string typeLine          = "Type          : " + type;
  std::string levelLine         = "Level         : " + std::to_string(level);
  std::string hpLine            = "HP            : " + std::to_string(hp);
  std::string manaLine          = "Mana          : " + std::to_string(mana);
  std::string strengthLine      = "Strength      : " + std::to_string(strength);
  std::string agilityLine       = "Agility       : " + std::to_string(agility);
  std::string intelligenceLine  = "Intelligence  : " + std::to_string(intelligence);
  
  showMessage(style);

  cout << "═══════════════════════════════════════" << endl;
  cout << namaLine << endl;
  cout << typeLine << endl;
  cout << levelLine << endl;
  cout << hpLine << endl;
  cout << manaLine << endl;
  cout << strengthLine << endl;
  cout << agilityLine << endl;
  cout << intelligenceLine << endl;
  cout << "═══════════════════════════════════════" << endl;
  std::cout << "Are you sure? (Y/N): ";

  std::string confirm;
  std::cin >> confirm;
  return confirm == "y" || confirm == "Y";
}

void IOHandler::showSkillMenu() {
    while (true) {
        std::vector<std::string> options = {"1. View Skill Tree", "2. ", "3. Inventory & Equip", "4. Skill", "5. Exit", "6. ???????"};
        int choice = cli_menu::runMenu(options, "Main Menu");
        std::cout << "You chose: " << options[choice] << "\n";

    }
}

bool pressEnterToContinue1() {
    std::string temp;
    std::getline(std::cin, temp);  // tunggu sampai user tekan Enter
    return true;
}

bool pressEnterToContinue() {
    // Buang sisa karakter dalam buffer
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Tunggu sampai user benar-benar tekan Enter
    std::string temp;
    std::getline(std::cin, temp);
    return true;
}

string inputName() {
  std::cout << R"(
    ╔════════════════════════════════╗
    ║     Input Character Name       ║
    ╠════════════════════════════════╣
    ║ >                              ║
    ╚════════════════════════════════╝
  )";
  std::cout << "\033[2A";
  std::cout << "\033[6C";
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  string name;
  std::getline(std::cin, name);
  return name;
}

string inputCodeCheat() {
    std::cout << R"(
    > return 'back' to the menu

      ╔═════════════════════════════════════════╗
      ║      Perkataan Bayu Sang Pahlawan       ║
      ╠═════════════════════════════════════════╣
      ║ >                                       ║
      ╚═════════════════════════════════════════╝
    )";
    std::cout << "\033[2A";
    std::cout << "\033[6C";
    string name;
    // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);
    return name;
  }

int chooseCharacter() {
  std::cout << R"(
    ╔════════════════════════════════╗
    ║       Choose Your Role         ║
    ╠════════════════════════════════╣
    ║  1. Assassin                   ║
    ║  2. Berserker                  ║
    ║  3. Fighter                    ║
    ║  4. Mage                       ║
    ║  5. Necromancer                ║
    ╠════════════════════════════════╣
    ║ >                              ║
    ╚════════════════════════════════╝
  )";
  std::cout << "\033[2A";
  std::cout << "\033[6C";
  string characterType;
  std::cin >> characterType;
  if (characterType != "1" && characterType != "2" && characterType != "3" && characterType != "4" && characterType != "5")
  {
    return 0;    
  }
  
  return stoi(characterType);
}

void clearScreen() {
  #ifdef _WIN32
      system("cls");  // Windows
  #else
      system("clear"); // Unix/Linux/macOS
  #endif
  }
int shopMenu () {
    std::cout << R"(
        ╔════════════════════════════════╗
        ║             SHOP               ║
        ╠════════════════════════════════╣
        ║  1. Weapon                     ║
        ║  2. Armor                      ║
        ║  3. Potion                     ║
        ║  4. Pendant                    ║
        ║  5. Sell Item                  ║
        ║  6. Return                     ║
        ╠════════════════════════════════╣
        ║ >                              ║
        ╚════════════════════════════════╝
      )";
      std::cout << "\033[2A";
      std::cout << "\033[6C";
      int shopChoice;
      std::cin >> shopChoice;
      std::cout << "\n\n";
      return shopChoice;
}
#endif
