# Chest hook research — Geometry Dash 2.2091

## Target
- Geometry Dash 2.2091
- Geode 6.0.0
- Android32 and Windows x64

## Stat identifiers
The current external 2.2091 stats reference maps:
- Demon Keys: stat `21`
- Gold Keys: stat `43`
- Mana Orbs: stat `14`

Earlier Hilo Hack revisions incorrectly used `14` for Demon Keys. That value is Mana Orbs and must never be used for the Demon Key bypass. The 0.5.3 source changed the Demon Key identifier to `21`.

This mapping is a research lead, not a substitute for confirming the exact Android32 and Win64 binaries and runtime behavior.

## Native chest flow findings
The 2.2091 Win64 decompilation of `GameStatsManager::unlockSecretChest` shows calls to:
- `isSecretChestUnlocked`
- `getStat`
- `setStat`
- `preProcessReward`
- `registerRewardsFromItem`
- updates to the treasure-room chest dictionaries

The Win64 decompilation of `SecretRewardsLayer::onGoldChest` shows it obtains a key stat, checks for an unopened chest, checks the available key count, decrements the stat, processes/registers the reward, and updates the unlocked-gold label.

This supports preserving the native reward-registration flow. It does not prove that the current hooks intercept the correct Android call paths or that a modded open survives a full save/reload cycle.

## Current implementation warning
The 0.5.3 implementation overrides general `getStat` and `setStat` calls during chest-opening scopes. This broad interception is still considered unsafe because user testing reported key-count corruption and chest-state persistence failures. Do not treat the implementation as fixed.

## Required validation
1. Confirm stat IDs and function signatures against Android32 and Win64 2.2091 separately.
2. Identify the exact cost/eligibility check and the exact reward-registration write for each chest type.
3. Prefer a narrow hook at the cost check; do not fabricate balances through general-purpose stat accessors.
4. Verify real key balances before/after opening.
5. Save, fully close the game, relaunch, and verify chest state and rewards on a disposable test save.
6. Keep releases blocked until all tests pass.


## Additional 2.2091 Win64 findings (2026-12-14)

- The Win64 `SecretRewardsLayer::onGoldChest` pseudocode reads and decrements the same stat using an internal string literal referenced by the binary as `word_1407380E4`. The decompilation page does not expose that literal's text in the pseudocode. Therefore the source's hardcoded `"43"` has not been proven to be the Gold Key stat used by this handler.
- The same function uses `m_allTreasureRoomChests` to obtain reward data and writes the opened chest ID into `m_treasureRoomChests`, then calls reward preprocessing/registration and updates the Gold Keys label. This identifies the native chest-state container that must be followed through save serialization; merely showing the opened animation is not proof of persistence.
- Win64 `GameStatsManager::incrementStat` explicitly handles stat key 14 as Orbs. This is consistent with the prior warning that 14 is not a Demon Key ID. It does not establish the Android32 mapping.
- The latest Android32 runtime report says Orbs are still affected and opened chests still fail to persist. Android32 2.2091 function-level pseudocode was not available through the inspected decompilation view during this review. Do not port Win64 assumptions to Android32 or ship another build based on them.

## Next investigation targets

1. Resolve the actual string contents behind the Win64 gold-key literal and compare with the Android32 binary.
2. Inspect Android32 `SecretRewardsLayer::onGoldChest`, `GameStatsManager::unlockSecretChest`, `getStat`, and `setStat` call paths directly.
3. Trace serialization/deserialization of `m_treasureRoomChests` and the equivalent Demon Chest state, then compare before/after save and reload on a disposable save.
4. Replace the current broad stat interception only after those platform-specific facts are established.
