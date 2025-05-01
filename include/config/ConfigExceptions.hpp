#ifndef __CONFIGEXCEPTIONS__HPP__
#define __CONFIGEXCEPTIONS__HPP__

#include <exception>
#include <stdexcept>
#include <string>

class ConfigException : public std::runtime_error {
public:
    explicit ConfigException(const std::string& message)
        : std::runtime_error(message) {}
};
class ConfigNotFoundException : public ConfigException {
public:
    explicit ConfigNotFoundException(const std::string& filePath)
        : ConfigException("Config not found: " + filePath) {}
};
class ConfigInvalidException : public ConfigException {
public:
    explicit ConfigInvalidException(const std::string& filePath)
        : ConfigException("Config invalid: " + filePath) {}
};

#endif