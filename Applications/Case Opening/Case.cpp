#include "Case.h"
#include <random>
#include <stdexcept>

Skin Case::open() const {
    if (skins_.empty()) {
        throw std::runtime_error("Case has no skins");
    }

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dist(0.0, 1.0);

    double roll = dist(gen);

    for (const auto& skin : skins_) {
        roll -= dropRate(skin.getRarity());
        if (roll <= 0.0) {
            return skin;
        }
    }

    // fallback (din cauza erorilor floating point)
    return skins_.back();
}
