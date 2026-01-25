#ifndef CASE_LOADER_H
#define CASE_LOADER_H

#include <vector>
#include "Case.h"

struct CaseLoader {
    static Case makeRevolution(double price) {
        Case c(price);
        c.addSkin(Skin("Blue Laminate", 1.50, Rarity::ConsumerGrade));
        c.addSkin(Skin("Urban Hazard", 3.00, Rarity::MilSpec));
        c.addSkin(Skin("Cartel", 12.00, Rarity::Restricted));
        c.addSkin(Skin("Vulcan", 40.00, Rarity::Classified));
        c.addSkin(Skin("Asiimov", 120.00, Rarity::Covert));
        return c;
    }

    static std::vector<Case> loadCases() {
        std::vector<Case> cases;
        cases.reserve(6);
        cases.push_back(makeRevolution(0.25));
        cases.push_back(makeRevolution(0.50));
        cases.push_back(makeRevolution(1.00));
        cases.push_back(makeRevolution(1.50));
        cases.push_back(makeRevolution(2.00));
        cases.push_back(makeRevolution(5.00));
        return cases;
    }
};

#endif // CASE_LOADER_H
#ifndef CASE_LOADER_H
#define CASE_LOADER_H

#include <vector>
#include "Case.h"

using namespace std;

namespace CaseLoader {
    vector<Case> loadCases();
}

#endif