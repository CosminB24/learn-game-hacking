#ifndef RARITY_H
#define RARITY_H

#include <ostream>
#include <string>

using namespace std;

enum class Rarity {
    ConsumerGrade,
    MilSpec,
    Restricted,
    Classified,
    Covert
};

inline double dropRate(Rarity r) noexcept{
    switch (r)
    {
    case Rarity::ConsumerGrade:    return 0.69;
    case Rarity::MilSpec: return 0.17;
    case Rarity::Restricted: return 0.9;
    case Rarity::Classified: return 0.4;
    case Rarity::Covert: return 0.1;
    }
    return 0.0;
}

inline const char* to_string(Rarity r) noexcept {
    switch (r) {
    case Rarity::ConsumerGrade:    return "Consumer Grade";
    case Rarity::MilSpec:  return "Mil-Spec";
    case Rarity::Restricted:      return "Restricted";
    case Rarity::Classified:      return "Classified";
    case Rarity::Covert: return "Covert";
    }
    return "Unknown";
}

inline ostream& operator<<(ostream& os, Rarity r) {
    return os << to_string(r);
}

#endif