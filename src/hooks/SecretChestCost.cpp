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

    // Temporarily supplies enough keys only while the game's native chest
    // handler runs. The exact original balance is restored immediately after.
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

        int const originalKeys = stats->getStat(kDemonKeysStat);
        {
            ScopedKeyBalance temporaryKeys(stats, kDemonKeysStat);
            SecretRewardsLayer::onSelectItem(sender);
        }

        markBypassUsed();

        if (m_keysLabel) {
            auto const text = std::to_string(originalKeys);
            m_keysLabel->setString(text.c_str());
        }

        log::info(
            "[HiloHack] Demon chest handler finished; Demon Keys restored to {}",
            originalKeys
        );
    }

    void onGoldChest(cocos2d::CCObject* sender) {
        auto* stats = GameStatsManager::sharedState();
        if (!stats || !sender) {
            return SecretRewardsLayer::onGoldChest(sender);
        }

        int const originalKeys = stats->getStat(kGoldKeysStat);
        {
            ScopedKeyBalance temporaryKeys(stats, kGoldKeysStat);
            SecretRewardsLayer::onGoldChest(sender);
        }

        markBypassUsed();

        if (m_goldKeysLabel) {
            auto const text = std::to_string(originalKeys);
            m_goldKeysLabel->setString(text.c_str());
        }

        log::info(
            "[HiloHack] Gold chest handler finished; Gold Keys restored to {}",
            originalKeys
        );
    }
};

// Geometry Dash recalculates and validates saved chest rewards during load.
// That recount can remove chest entries that were opened without earned keys.
// Once Hilo Hack has been used, skip that recount so the native opened-chest
// records survive reload. This is intentionally limited to saves where the
// bypass has been used at least once.
class $modify(HiloChestBypassGameStatsManager, GameStatsManager) {
    void recountSpecialStats() {
        if (Mod::get()->getSavedValue<bool>(kPreserveChestRecords, false)) {
            log::info(
                "[HiloHack] Skipping recountSpecialStats to preserve opened chest records"
            );
            return;
        }

        GameStatsManager::recountSpecialStats();
    }
};
