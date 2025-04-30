#ifndef _H_DUNGEON_EXCEPTIONS_HPP_
#define _H_DUNGEON_EXCEPTIONS_HPP_

#include <stdexcept>
#include <string>

class DungeonException : public std::runtime_error {
public:
    explicit DungeonException(const std::string& message = "Unknown dungeon exception")
        : std::runtime_error("DungeonException: " + message) {}
};

class DungeonNullPointerException : public DungeonException {
public:
    explicit DungeonNullPointerException(const std::string& message = "Null pointer encountered")
        : DungeonException("NullPointerException: " + message) {}
};

class DungeonLogicException : public DungeonException {
public:
    explicit DungeonLogicException(const std::string& message = "Game logic error")
        : DungeonException("LogicException: " + message) {}
};

#endif