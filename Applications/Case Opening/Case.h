#ifndef CASE_H
#define CASE_H

#include <vector>
#include <random>
#include "Skin.h"

class Case {
public:
    explicit Case(double price = 0.0) : price_(price) {}

    double getPrice() const { return price_; }
    void setPrice(double p) { price_ = p; }

    void addSkin(const Skin& s) { skins_.push_back(s); }
    const std::vector<Skin>& getSkins() const { return skins_; }

    Skin open() const {
        if (skins_.empty()) {
            return Skin("Empty", 0.0, Rarity::ConsumerGrade);
        }
        std::vector<double> weights;
        weights.reserve(skins_.size());
        for (const auto& s : skins_) {
            weights.push_back(dropRate(s.getRarity()));
        }
        std::random_device rd;
        std::mt19937 gen(rd());
        std::discrete_distribution<std::size_t> dist(weights.begin(), weights.end());
        return skins_[dist(gen)];
    }

private:
    double price_;
    std::vector<Skin> skins_;
};

#endif
