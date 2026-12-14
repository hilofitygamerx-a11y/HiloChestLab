#include <Geode/Geode.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>
#include <Geode/modify/GameStatsManager.hpp>

#include <string>

using namespace geode::prelude;

namespace {
    constexpr char kDemonKeysStat[] = "21";
    constexpr char kGoldKeysStat[] = "43";
    constexpr int kTemporaryKeyBalance = 999999;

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

        int originalBalance() const {
            return m_originalBalance;
        }

    private:
        GameStatsManager* m_stats;
        char const* m_statKey;
        int m_originalBalance;
    };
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
