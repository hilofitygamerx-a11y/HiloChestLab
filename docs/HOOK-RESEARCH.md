# Chest hook research — HiloChestLab 0.5.0

## Binary and SDK examined
The target is Geometry Dash 2.2091 with Android32 and Windows x64 Geode builds.

The Geode 2.2091 bindings define `GameStatsManager::unlockGoldChest(int)` as an inline function. Its implementation checks stat `43` (Gold Keys), subtracts one, processes the reward, and records the unlocked chest.

The game's `SecretRewardsLayer::onGoldChest(CCObject*)` handler selects the next Golden Chest and runs the normal opening flow. The handler is used as the hook point so the game continues to perform its own reward processing.

## Secret Chest behavior
The Android implementation returns zero from `GameStatsManager::keyCostForSecretChest(int)`. The Windows implementation temporarily supplies local Demon Keys while calling the original unlock routine, then restores the previous balance.

## Golden Chest implementation
The `SecretRewardsLayer::onGoldChest` hook temporarily sets Gold Key stat `43` to a large local balance, calls the original handler, and restores the previous Gold Key balance. The displayed Gold Key count is then refreshed.

This is an experimental implementation. Compilation does not prove that the hook registers correctly or that every Golden Chest path behaves as expected in-game.

## Test notes
- Back up the local save before testing.
- Test one unopened Golden Chest first and verify both reward state and Gold Key balance.
- Chest openings may permanently record rewards and chest state locally.
- Disabling the mod does not undo changes already saved.
- Build Android32 and Win64 separately; never reuse one platform binary for another.
