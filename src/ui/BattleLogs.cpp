#include "../../include/ui/BattleLogs.hpp"

std::queue<std::string> BattleLogs::battle_logs;

void BattleLogs::addLog(const std::string& log) {
    battle_logs.push(log);
}
std::queue<std::string> BattleLogs::getLogs() {
    std::queue<std::string> logs_copy = battle_logs;
    while (!battle_logs.empty()) {
        battle_logs.pop();
    }
    return logs_copy;
}