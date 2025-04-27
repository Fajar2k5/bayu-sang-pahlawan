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
    std::string itemID;
    std::string name;
    std::string rarity;                 // E, D, C, B, A, S
    std::vector<Effect> effects;        // Effects granted by an item. Rarity guarantees some amount of effects

    // Item status
    bool perishable;                    // Perishable items should be destructed after use
    int durability;

    // Rarity scales item stats
    double rarityScaling() const;

    // Factory may modify rarity
    void setRarity(const std::string& rarity);
    void setPerishable(bool perishable);
    void renewDurability();
    void erodeDurability(int amount);
    friend class ItemFactory;
public:
    // Data from config files. 
    Item(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects);
    
    // Item object copying
    Item(const Item& other);
    Item& operator=(const Item& other);
    
    virtual ~Item();

    // Equality by comparing itemID
    bool operator==(const Item& other) const;
    
    // Getters
    virtual std::string getType() const = 0;    // Identify object subclass type
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getRarity() const;
    const std::vector<Effect>& getEffects() const;

    // Item usage
    bool isPerishable() const;
    int getDurability() const;
    virtual void use() = 0; 
};

#endif