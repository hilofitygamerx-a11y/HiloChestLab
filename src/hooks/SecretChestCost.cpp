#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>

using namespace geode::prelude;

// keyCostForSecretChest is emitted inline by the Win64 bindings, so Geode's
// generated $modify hook intentionally rejects it on Windows. Keep the direct
// zero-cost hook on Android, where the generated binding accepts it.
#if defined(GEODE_IS_WINDOWS)
class $modify(HiloChestLabGameStatsManager, GameStatsManager) {
    GJRewardItem* unlockSecretChest(int chestID) {
        // The Windows path temporarily supplies enough local Demon Keys for
        // the game's own unlock routine, then restores the original balance.
        // Chest rewards and unlocked state are still saved by the game.
        constexpr char DEMON_KEY_STAT[] = "14";
        const int previousKeys = this->getStat(DEMON_KEY_STAT);
        this->setStat(DEMON_KEY_STAT, previousKeys + 100000);

        auto* reward = GameStatsManager::unlockSecretChest(chestID);

        this->setStat(DEMON_KEY_STAT, previousKeys);
        return reward;
    }
};
#else
class $modify(HiloChestLabGameStatsManager, GameStatsManager) {
    int keyCostForSecretChest(int chestID) {
        (void)chestID;
        return 0;
    }
};
#endif
