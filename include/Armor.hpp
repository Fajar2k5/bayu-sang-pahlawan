#ifndef ARMOR_HPP
#define ARMOR_HPP

#include "Item.hpp"

class Armor : public Item {
protected:
    std::string armorType;       // Head, Body, Legs
    int base_defense;            // Base defense of the armor
public:
    Armor(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects, const std::string& armorType, int base_defense);
    
    // Item object copying
    Armor(const Armor& other);
    Armor& operator=(const Armor& other);
    
    virtual ~Armor();
    
    // Getters
    virtual std::string getType() const override;
    const std::string& getArmorType() const;
    int getBaseDefense() const;
    // Setters
    void setBaseDefense(int base_defense);
    
    virtual void use() override;
};

#endif