# Chest hook research — HiloChestLab 0.4.4

## Binary examined
User-provided Geometry Dash APK version 2.2091 contains ARM32 (armeabi-v7a) and ARM64 (arm64-v8a) libraries.

## Confirmed function behavior
The libraries retain symbols for GameStatsManager::keyCostForSecretChest(int), GameStatsManager::unlockSecretChest(int), SecretRewardsLayer::onSelectItem(CCObject*), and SecretRewardsLayer::onGoldChest(CCObject*).

Disassembly analysis indicates unlockSecretChest obtains the reward, reads the Demon Key stat, asks keyCostForSecretChest for the cost, compares and subtracts that cost, then records the reward. The cost function exists in both ARM ABIs.

## Experimental implementation
src/hooks/SecretChestCost.cpp uses a Geode $modify hook to return zero from keyCostForSecretChest(int). This is a source-level hypothesis, not proof that the matching SDK exposes the exact declaration or that the hook registers at runtime. Build logs and device testing are required.

## Test notes
- Back up the local save before testing.
- Chest openings may permanently record reward and chest state locally.
- Disabling the mod does not undo saved rewards.
- Build Android32 and Win64 separately; never reuse one platform binary for another.
