#ifndef SKIN_H
#define SKIN_H

#include <string>
#include "Rarity.h"

class Skin {
public:
    Skin(std::string name, double price, Rarity rarity)
        : name_(name), price_(price), rarity_(rarity) {}

    std::string getName() const { return name_; }
    double getPrice() const { return price_; }
    Rarity getRarity() const { return rarity_; }

    void setName(std::string n) { name_ = n; }
    void setPrice(double p) { price_ = p; }
    void setRarity(Rarity r) { rarity_ = r; }

private:
    std::string name_;
    double price_;
    Rarity rarity_;
};

#endif
