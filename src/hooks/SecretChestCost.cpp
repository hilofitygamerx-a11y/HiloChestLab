#include <Geode/Geode.hpp>

using namespace geode::prelude;

// Chest-cost hooks are intentionally disabled for now.
//
// The previous implementation intercepted GameStatsManager::getStat and
// setStat globally while chest handlers were running. Runtime tests showed
// currency corruption (including Orbs), unreliable key balances, and chest
// state that did not survive save/reload. The exact Android32 2.2091 stat
// strings and save path have not yet been verified.
//
// Do not re-enable a fabricated-balance or broad getStat/setStat hook.
// Implement a platform-verified, call-site-specific cost bypass first.
