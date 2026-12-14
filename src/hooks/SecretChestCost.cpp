#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
using namespace geode::prelude;

// Experimental hook for Geometry Dash 2.2091.
// Returning zero is intended to make the game's normal chest unlock flow
// calculate a zero local Demon Key cost. Compilation and in-game behavior
// still require validation against the exact Geode SDK bindings.
class $modify(HiloChestLabGameStatsManager, GameStatsManager) {
    int keyCostForSecretChest(int chestID) {
        (void)chestID;
        return 0;
    }
};
