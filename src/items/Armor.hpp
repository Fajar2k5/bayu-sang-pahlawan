#ifndef ARMOR_HPP
#define ARMOR_HPP

#include "Item.hpp"

class Armor : public Item {
protected:
    int base_defense;            // Base defense of the armor
public:
    Armor(int id, const std::string& name, const std::string& rarity, int level, const std::vector<Effect>& effects, int base_defense);
    
    // Item object copying
    Armor(const Armor& other);
    Armor& operator=(const Armor& other);
    
    virtual ~Armor() override;
    
    // Getters
    virtual const std::string& getType() const override;
    int getBaseDefense() const;
    
    // Setters
    void setBaseDefense(int base_defense);
};

#endif