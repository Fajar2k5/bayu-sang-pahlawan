#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>
#include <vector>

// !! Sementara. Hapus nanti
class Effect {
protected:
    int effectID;                      // ID of the effect
    std::string effectName;            // Name of the effect
};

// Item abstract class
// Derived class objects identified by getType() method
class Item {
protected:
    // Item info
    int itemID;
    std::string name;
    std::string rarity;                 // E, D, C, B, A, S
    std::vector<Effect> effects;        // Effects granted by an item. Rarity guarantees some amount of effects
    std::string type;

    // Item status
    bool perishable;                    // Perishable items should be destructed after use
public:
    // Data from config files. 
    Item(int id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects);
    
    // Item object copying
    Item(const Item& other);
    Item& operator=(const Item& other);
    
    virtual ~Item();
    
    // Getters
    const std::string& getType() const;

    int getItemID() const;
    const std::string& getName() const;
    const std::string& getRarity() const;
    const std::vector<Effect>& getEffects() const;

    // Setters
    void setItemID(int id);
    void setName(const std::string& name);
    void setRarity(const std::string& rarity);
    void setEffects(const std::vector<Effect>& effects);

    // Rarity scales item stats
    double rarityScaling() const;

    // Item usage
    bool isPerishable() const;
    void setPerishable(bool perishable);
    // Maybe method lain: use(), equip(), unequip(), update() ...
};

#endif