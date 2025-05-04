#ifndef BATTLELOGS_HPP
#define BATTLELOGS_HPP

#include <queue>
#include <string>
class BattleLogs {
    public:
        static std::queue<std::string> battle_logs;
        static void addLog(const std::string& log);
        static std::queue<std::string> getLogs();
};

#endif