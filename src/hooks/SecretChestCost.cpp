#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>

#include <cstdint>

using namespace geode::prelude;

namespace {
    // Diagnostic-only scope. No stat values are changed or suppressed.
    thread_local unsigned s_chestTraceDepth = 0;

    struct TraceScope {
        char const* m_name;

        explicit TraceScope(char const* name) : m_name(name) {
            ++s_chestTraceDepth;
            log::info("[HiloTrace] BEGIN {} depth={}", m_name, s_chestTraceDepth);
        }

        ~TraceScope() {
            log::info("[HiloTrace] END {} depth={}", m_name, s_chestTraceDepth);
            --s_chestTraceDepth;
        }

        TraceScope(TraceScope const&) = delete;
        TraceScope& operator=(TraceScope const&) = delete;
    };

    void logCallsite(char const* operation, char const* key, int value, void* caller) {
        log::info(
            "[HiloTrace] {} key='{}' value={} caller={}",
            operation,
            key ? key : "<null>",
            value,
            caller
        );
    }
}

class $modify(HiloTraceGameStatsManager, GameStatsManager) {
    int getStat(char const* key) {
        void* const caller = __builtin_return_address(0);
        int const result = GameStatsManager::getStat(key);
        if (s_chestTraceDepth > 0) {
            logCallsite("getStat", key, result, caller);
        }
        return result;
    }

    void setStat(char const* key, int value) {
        void* const caller = __builtin_return_address(0);
        if (s_chestTraceDepth > 0) {
            logCallsite("setStat(requested)", key, value, caller);
        }
        GameStatsManager::setStat(key, value);
    }

    GJRewardItem* unlockSecretChest(int chestID) {
        TraceScope trace("GameStatsManager::unlockSecretChest");
        log::info("[HiloTrace] unlockSecretChest chestID={}", chestID);
        auto* result = GameStatsManager::unlockSecretChest(chestID);
        log::info(
            "[HiloTrace] unlockSecretChest RETURN chestID={} result={}",
            chestID,
            static_cast<void*>(result)
        );
        return result;
    }
};

class $modify(HiloTraceSecretRewardsLayer, SecretRewardsLayer) {
    void onGoldChest(cocos2d::CCObject* sender) {
        TraceScope trace("SecretRewardsLayer::onGoldChest");
        log::info(
            "[HiloTrace] onGoldChest sender={}",
            static_cast<void*>(sender)
        );
        SecretRewardsLayer::onGoldChest(sender);
        log::info("[HiloTrace] onGoldChest RETURN");
    }
};
