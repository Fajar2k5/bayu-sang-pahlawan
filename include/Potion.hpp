#ifndef POTION_HPP
#define POTION_HPP

#include "Item.hpp"

class Potion : public Item {
protected:
public:
    Potion(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects);
    
    // Item object copying
    Potion(const Potion& other);
    Potion& operator=(const Potion& other);
    
    virtual ~Potion();

    virtual std::string getType() const override;

    // Potion usage
    const std::vector<Effect>& usePotion(); // Alias for getEffects()

    virtual void use() override;
};

#endif