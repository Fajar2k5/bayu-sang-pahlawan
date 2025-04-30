#ifndef _HPP_INVENTORYEXCEPTION
#define _HPP_INVENTORYEXCEPTION
#include <exception>
#include <stdexcept>
#include <string>


class InventoryException : public std::runtime_error {
public:
    explicit InventoryException(const std::string& message)
        : std::runtime_error(message) {}
};
class ItemNotFoundException : public InventoryException {
public:
    explicit ItemNotFoundException(const std::string& itemName)
        : InventoryException("Item not found: " + itemName) {}
};
class InventoryFullException : public InventoryException {
public:
    explicit InventoryFullException()
        : InventoryException("Inventory is full") {}
};
class InvalidItemException : public InventoryException {
public:
    explicit InvalidItemException(const std::string& itemName)
        : InventoryException("Invalid item: " + itemName) {}
};
class InsufficientQuantityException : public InventoryException {
public:
    explicit InsufficientQuantityException(const std::string& itemName, int quantity)
        : InventoryException("Insufficient quantity of item: " + itemName + ", requested: " + std::to_string(quantity)) {}
};
class InvalidEquipException : public InventoryException {
public:
    explicit InvalidEquipException(const std::string& itemName)
        : InventoryException("Invalid item for equipping: " + itemName) {}
};
#endif
