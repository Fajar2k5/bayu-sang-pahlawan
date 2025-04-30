#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "Item.hpp"

class Weapon : public Item {
protected:
    int baseDamage;           // Bonus damage after other multipliers
public:
    Weapon(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect*>& effects, int baseDamage);
    
    // Item object copying
    Weapon(const Weapon& other);
    Weapon& operator=(const Weapon& other);
    
    virtual ~Weapon();
    
    // Getters
    virtual std::string getType() const override;
    int getBaseDamage() const;
    
    // Setters
    void setBaseDamage(int bonus_damage);

    void use() override;
};
#endif