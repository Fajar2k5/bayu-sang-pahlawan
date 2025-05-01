#ifndef _HPP_ITEMEXCEPTION
#define _HPP_ITEMEXCEPTION

#include <exception>
#include <stdexcept>

class ItemException : public std::runtime_error {
public:
    explicit ItemException(const std::string& message) : std::runtime_error(message) {};
};

class ItemNotFoundException : public ItemException {
public:
    explicit ItemNotFoundException(const std::string& itemID)
        : ItemException("Item with itemID " + itemID + " not found") {}
};

class ItemConfigLoadException : public ItemException {
public:
    explicit ItemConfigLoadException(const std::string& message)
        : ItemException("Failed loading item config: " + message) {}
};

class BrokenItemException : public ItemException {
public:
    explicit BrokenItemException(const std::string& itemID, const std::string& itemName)
        : ItemException("Item " + itemName + " (itemID: " + itemID + " ) is worn down") {}
};

#endif