#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "Item.hpp"

class Weapon : public Item {
protected:
    int base_damage;            // Base damage of the weapon
    int bonus_damage;           // Bonus damage after other multipliers
public:
    Weapon(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects, int base_damage, int bonus_damage);
    
    // Item object copying
    Weapon(const Weapon& other);
    Weapon& operator=(const Weapon& other);
    
    virtual ~Weapon();
    
    // Getters
    virtual std::string getType() const override;
    int getBaseDamage() const;
    int getBonusDamage() const;
    
    // Setters
    void setBaseDamage(int base_damage);
    void setBonusDamage(int bonus_damage);

    void use() override;
};
#endif