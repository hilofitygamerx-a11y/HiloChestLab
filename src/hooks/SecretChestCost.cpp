#include <Geode/Geode.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>
#include <Geode/modify/GameStatsManager.hpp>

#include <string>

using namespace geode::prelude;

namespace {
    constexpr char kDemonKeysStat[] = "21";
    constexpr char kGoldKeysStat[] = "43";
    constexpr int kTemporaryKeyBalance = 999999;
    constexpr char kPreserveChestRecords[] = "preserve-bypassed-chest-records";

    class ScopedKeyBalance {
    public:
        ScopedKeyBalance(GameStatsManager* stats, char const* statKey)
          : m_stats(stats), m_statKey(statKey),
            m_originalBalance(stats->getStat(statKey)) {
            m_stats->setStat(m_statKey, kTemporaryKeyBalance);
        }

        ~ScopedKeyBalance() {
            if (m_stats) {
                m_stats->setStat(m_statKey, m_originalBalance);
            }
        }

        ScopedKeyBalance(ScopedKeyBalance const&) = delete;
        ScopedKeyBalance& operator=(ScopedKeyBalance const&) = delete;

    private:
        GameStatsManager* m_stats;
        char const* m_statKey;
        int m_originalBalance;
    };

    void markBypassUsed() {
        Mod::get()->setSavedValue<bool>(kPreserveChestRecords, true);
    }
}

class $modify(HiloChestBypass, SecretRewardsLayer) {
    void onSelectItem(cocos2d::CCObject* sender) {
        auto* stats = GameStatsManager::sharedState();
        if (!stats || !sender) {
            return SecretRewardsLayer::onSelectItem(sender);
        }

        auto* node = static_cast<cocos2d::CCNode*>(sender);
        int const chestId = node->getTag();
        int const originalKeys = stats->getStat(kDemonKeysStat);

        log::info(
            "[HiloTrace] Demon click: chestId={}, keysBefore={}",
            chestId, originalKeys
        );

        markBypassUsed();

        {
            ScopedKeyBalance temporaryKeys(stats, kDemonKeysStat);
            SecretRewardsLayer::onSelectItem(sender);
        }

        // Native onSelectItem saves while the temporary key balance is active.
        // Save again after restoring the user's real balance.
        GameManager::sharedState()->save(false);

        if (m_keysLabel) {
            auto const text = std::to_string(originalKeys);
            m_keysLabel->setString(text.c_str());
        }

        log::info(
            "[HiloTrace] Demon handler returned: chestId={}, keysRestored={}, saveAfterRestore=called",
            chestId, stats->getStat(kDemonKeysStat)
        );
    }

    void onGoldChest(cocos2d::CCObject* sender) {
        auto* stats = GameStatsManager::sharedState();
        if (!stats || !sender) {
            return SecretRewardsLayer::onGoldChest(sender);
        }

        int const originalKeys = stats->getStat(kGoldKeysStat);

        log::info(
            "[HiloTrace] Gold chest click: goldKeysBefore={}",
            originalKeys
        );

        markBypassUsed();

        {
            ScopedKeyBalance temporaryKeys(stats, kGoldKeysStat);
            SecretRewardsLayer::onGoldChest(sender);
        }

        // Persist the restored Gold Key balance after the native chest save.
        GameManager::sharedState()->save(false);

        if (m_goldKeysLabel) {
            auto const text = std::to_string(originalKeys);
            m_goldKeysLabel->setString(text.c_str());
        }

        log::info(
            "[HiloTrace] Gold chest handler returned: goldKeysRestored={}, saveAfterRestore=called",
            stats->getStat(kGoldKeysStat)
        );
    }
};

class $modify(HiloChestBypassGameStatsManager, GameStatsManager) {
    void recountSpecialStats() {
        if (Mod::get()->getSavedValue<bool>(kPreserveChestRecords, false)) {
            log::info(
                "[HiloTrace] Skipping recountSpecialStats; preserve flag is true"
            );
            return;
        }

        log::info(
            "[HiloTrace] recountSpecialStats running normally; preserve flag is false"
        );
        GameStatsManager::recountSpecialStats();
    }
};
