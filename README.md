# HiloChestLab

**Version:** 0.5.0  
**Status:** experimental; automated build and in-game testing are required for each update.

A Geode project for controlled local testing of Geometry Dash Treasure Room chest-cost behavior.

## Targets
- Geometry Dash 2.2091
- Geode 6.0.0 (declared target)
- Android32 and Windows x64

## Experimental behavior
- Secret Chests: the Android hook returns zero from `GameStatsManager::keyCostForSecretChest(int)`. The Windows path temporarily supplies local Demon Keys while the game's original unlock routine runs.
- Golden Chests: the `SecretRewardsLayer::onGoldChest` hook temporarily supplies Gold Keys (stat `43`) while the game's original handler runs, then restores the previous Gold Key balance and refreshes the displayed count.

A successful build does not prove runtime behavior. Test on a backed-up local save and verify both the reward and key balances.

## Build
See BUILDING.md. GitHub Actions builds Android32 and Win64 as separate artifacts.

## Save warning
Back up the Geometry Dash save before testing. Opening chests can permanently record rewards and chest state. Disabling the mod does not undo changes already saved.
