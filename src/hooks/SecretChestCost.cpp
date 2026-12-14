#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>
#include <cstring>
#include <string>

using namespace geode::prelude;

namespace {
    // These flags are active only while the game's chest-opening routine runs.
    // getStat reports a temporary virtual balance and setStat ignores the
    // corresponding deduction, so the real saved key counters are never edited.
    thread_local bool s_bypassGoldKeys = false;
    thread_local bool s_bypassDemonKeys = false;

    class ScopedFlag {
    public:
        explicit ScopedFlag(bool& flag) : m_flag(flag), m_previous(flag) {
            m_flag = true;
        }

        ~ScopedFlag() {
            m_flag = m_previous;
        }

        ScopedFlag(ScopedFlag const&) = delete;
        ScopedFlag& operator=(ScopedFlag const&) = delete;

    private:
        bool& m_flag;
        bool m_previous;
    };

    bool isVirtualKeyStat(char const* key) {
        return key &&
            ((s_bypassGoldKeys && std::strcmp(key, "43") == 0) ||
             (s_bypassDemonKeys && std::strcmp(key, "14") == 0));
    }
}

class $modify(HiloChestLabGameStatsManager, GameStatsManager) {
    int getStat(char const* key) {
        if (isVirtualKeyStat(key)) {
            return 100000;
        }
        return GameStatsManager::getStat(key);
    }

    void setStat(char const* key, int value) {
        if (isVirtualKeyStat(key)) {
            return;
        }
        GameStatsManager::setStat(key, value);
    }

#if defined(GEODE_IS_WINDOWS)
    GJRewardItem* unlockSecretChest(int chestID) {
        ScopedFlag bypass(s_bypassDemonKeys);
        return GameStatsManager::unlockSecretChest(chestID);
    }
#else
    int keyCostForSecretChest(int chestID) {
        (void)chestID;
        return 0;
    }
#endif
};

class $modify(HiloChestLabSecretRewardsLayer, SecretRewardsLayer) {
    void onGoldChest(cocos2d::CCObject* sender) {
        {
            ScopedFlag bypass(s_bypassGoldKeys);
            SecretRewardsLayer::onGoldChest(sender);
        }

        // Refresh from the real balance after the virtual-key scope ends.
        auto* stats = GameStatsManager::sharedState();
        if (m_goldKeysLabel && stats) {
            m_goldKeysLabel->setString(std::to_string(stats->getStat("43")).c_str());
        }
    }
};
