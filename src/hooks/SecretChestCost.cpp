#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>
#include <string>

using namespace geode::prelude;

// Golden Chests use Gold Keys (stat 43). Temporarily provide enough keys
// while the game's own onGoldChest handler performs the normal unlock flow,
// then restore the original balance so only the chest reward is retained.
class $modify(HiloChestLabSecretRewardsLayer, SecretRewardsLayer) {
    void onGoldChest(cocos2d::CCObject* sender) {
        auto* stats = GameStatsManager::sharedState();
        constexpr char GOLD_KEY_STAT[] = "43";
        const int previousGoldKeys = stats->getStat(GOLD_KEY_STAT);

        stats->setStat(GOLD_KEY_STAT, previousGoldKeys + 100000);
        SecretRewardsLayer::onGoldChest(sender);
        stats->setStat(GOLD_KEY_STAT, previousGoldKeys);

        if (m_goldKeysLabel) {
            m_goldKeysLabel->setString(std::to_string(previousGoldKeys).c_str());
        }
    }
};

// keyCostForSecretChest is emitted inline by the Win64 bindings, so Geode's
// generated $modify hook intentionally rejects it on Windows. Keep the direct
// zero-cost hook on Android, where the generated binding accepts it.
#if defined(GEODE_IS_WINDOWS)
class $modify(HiloChestLabGameStatsManager, GameStatsManager) {
    GJRewardItem* unlockSecretChest(int chestID) {
        // The Windows path temporarily supplies enough local Demon Keys for
        // the game's own unlock routine, then restores the original balance.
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
