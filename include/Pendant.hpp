#ifndef PENDANT_HPP
#define PENDANT_HPP

#include "Item.hpp"

class Pendant : public Item {
protected:
public:
    Pendant(const std::string& id, const std::string& name, const std::string& rarity, const std::vector<Effect>& effects);

    // Item object copying
    Pendant(const Pendant& other);
    Pendant& operator=(const Pendant& other);

    virtual ~Pendant();

    virtual std::string getType() const override;
    virtual void use() override;
};

#endif