#ifndef _H_BATTLE_EXCEPTIONS_HPP_
#define _H_BATTLE_EXCEPTIONS_HPP_

#include <stdexcept>
#include <string>

class BattleException : public std::runtime_error {
public:
    explicit BattleException(const std::string& message = "Unknown battle exception")
        : std::runtime_error("BattleException: " + message) {}
};

class BattleInvalidTargetException : public BattleException {
public:
    explicit BattleInvalidTargetException(const std::string& message = "Invalid target")
        : BattleException("InvalidTargetException: " + message) {}
};

class BattleTurnException : public BattleException {
public:
    explicit BattleTurnException(const std::string& message = "Turn error")
        : BattleException("TurnException: " + message) {}
};

class BattleNullPointerException : public BattleException {
public:
    explicit BattleNullPointerException(const std::string& message = "Null pointer encountered")
        : BattleException("NullPointerException: " + message) {}
};

class BattleLogicException : public BattleException {
public:
    explicit BattleLogicException(const std::string& message = "Game logic error")
        : BattleException("LogicException: " + message) {}
};

#endif