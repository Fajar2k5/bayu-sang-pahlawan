#ifndef PENDANT_HPP
#define PENDANT_HPP

#include "Item.hpp"

class Pendant : public Item {
protected:
public:
    Pendant(int id, const std::string& name, const std::string& rarity, int level, const std::vector<Effect>& effects);

    // Item object copying
    Pendant(const Pendant& other);
    Pendant& operator=(const Pendant& other);

    virtual ~Pendant() override;

    // Getters
    virtual const std::string& getType() const override;
};

#endif