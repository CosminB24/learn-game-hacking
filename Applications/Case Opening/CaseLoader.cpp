#include "CaseLoader.h"
#include "Skin.h"
#include "Rarity.h"

using namespace std;

namespace CaseLoader {

vector<Case> loadCases() {
   vector<Case> cases;

    Case prismaCase(2.50);

    prismaCase.addSkin(Skin("M4A4 | Emperor", 150.0, Rarity::Covert));
    prismaCase.addSkin(Skin("AK-47 | Uncharted", 35.0, Rarity::Restricted));
    prismaCase.addSkin(Skin("AWP | Athersis", 8.0, Rarity::Restricted));
    prismaCase.addSkin(Skin("FAMAS | Crypsis", 1.5, Rarity::MilSpec));

    cases.push_back(prismaCase);

    // ===== Case 2 =====
    Case dangerZoneCase(1.99);

    dangerZoneCase.addSkin(Skin("AK-47 | Asiimov", 400.0, Rarity::Covert));
    dangerZoneCase.addSkin(Skin("AWP | Neo-Noir", 60.0, Rarity::Covert));
    dangerZoneCase.addSkin(Skin("Glock-18 | Oxide Blaze", 0.80, Rarity::MilSpec));
    dangerZoneCase.addSkin(Skin("Nova | Wood Fired", 0.3, Rarity::MilSpec));

    cases.push_back(dangerZoneCase);

    return cases;
}

}
