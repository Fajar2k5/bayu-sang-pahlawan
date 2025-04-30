#ifndef _HPP_SHOPEXCEPTION
#define _HPP_SHOPEXCEPTION
#include <exception>
#include <stdexcept>
#include <string>

class ShopException : public std::runtime_error {
public:
    explicit ShopException(const std::string& message)
        : std::runtime_error(message) {}
};
class ItemNotFoundException : public ShopException {
public:
    explicit ItemNotFoundException(const std::string& itemName)
        : ShopException("Item not found: " + itemName) {}
};
class InsufficientStockException : public ShopException {
public:
    explicit InsufficientStockException(const std::string& itemName, int quantity)
        : ShopException("Insufficient stock of item: " + itemName + ", requested: " + std::to_string(quantity)) {}
};
class InvalidItemException : public ShopException {
public:
    explicit InvalidItemException(const std::string& itemName)
        : ShopException("Invalid item: " + itemName) {}
};
class InsufficientGoldException : public ShopException {
public:
    explicit InsufficientGoldException()
        : ShopException("Insufficient gold") {}
};
class InvalidTypeException : public ShopException {
public:
    explicit InvalidTypeException()
        : ShopException("Invalid item type") {}
};


#endif
