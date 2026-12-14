#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>
#include <cstring>
#include <string>

using namespace geode::prelude;

namespace {
    // The game uses stat 21 for Demon Keys and stat 43 for Gold Keys.
    // The bypass is active only while the native chest-unlock routine runs.
    thread_local bool s_bypassGoldKeys = false;
    thread_local bool s_bypassDemonKeys = false;

    class ScopedFlag {
    public:
        explicit ScopedFlag(bool& flag) : m_flag(flag), m_previous(flag) {
            m_flag = true;
        }
        ~ScopedFlag() { m_flag = m_previous; }

        ScopedFlag(ScopedFlag const&) = delete;
        ScopedFlag& operator=(ScopedFlag const&) = delete;

    private:
        bool& m_flag;
        bool m_previous;
    };

    bool isVirtualKeyStat(char const* key) {
        return key &&
            ((s_bypassGoldKeys && std::strcmp(key, "43") == 0) ||
             (s_bypassDemonKeys && std::strcmp(key, "21") == 0));
    }
}

class $modify(HiloHackGameStatsManager, GameStatsManager) {
    int getStat(char const* key) {
        if (isVirtualKeyStat(key)) return 100000;
        return GameStatsManager::getStat(key);
    }

    void setStat(char const* key, int value) {
        if (isVirtualKeyStat(key)) return;
        GameStatsManager::setStat(key, value);
    }

    // Keep the game's original unlock routine so it can register and save
    // the opened chest. Only its temporary key-balance check is bypassed.
    GJRewardItem* unlockSecretChest(int chestID) {
        ScopedFlag bypass(s_bypassDemonKeys);
        return GameStatsManager::unlockSecretChest(chestID);
    }

#if !defined(GEODE_IS_WINDOWS)
    // This binding is inline on Win64 and Geode explicitly rejects hooking it.
    // Keep the zero-cost hook only on Android32.
    int keyCostForSecretChest(int chestID) {
        (void)chestID;
        return 0;
    }
#endif
};

class $modify(HiloHackSecretRewardsLayer, SecretRewardsLayer) {
    void onGoldChest(cocos2d::CCObject* sender) {
        {
            ScopedFlag bypass(s_bypassGoldKeys);
            SecretRewardsLayer::onGoldChest(sender);
        }

        // Refresh the label after the bypass ends, using the real balance.
        auto* stats = GameStatsManager::sharedState();
        if (m_goldKeysLabel && stats) {
            m_goldKeysLabel->setString(std::to_string(stats->getStat("43")).c_str());
        }
    }
};
