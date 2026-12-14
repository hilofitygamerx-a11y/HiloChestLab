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
