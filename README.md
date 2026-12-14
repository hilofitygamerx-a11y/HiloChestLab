# HiloChestLab

**Version:** 0.4.4  
**Status:** experimental source; automated build has not yet been verified.

A Geode project for controlled local testing of Geometry Dash Treasure Room chest-cost behavior.

## Targets
- Geometry Dash 2.2091
- Geode v6.0.0 (declared target)
- Android32 and Windows x64

## Experimental behavior
The hook in src/hooks/SecretChestCost.cpp returns zero from GameStatsManager::keyCostForSecretChest(int), intending to let the game's original chest-unlock flow continue without reducing the local Demon Key stat.

This still needs to compile against the exact SDK bindings and pass an in-game test. A successful build alone does not prove runtime behavior.

## Build
See BUILDING.md. GitHub Actions is configured to build Android32 and Win64 and publish a combined artifact if the workflow succeeds.

## Save warning
Back up the Geometry Dash save before testing. Opening chests can permanently record rewards and chest state. Disabling the mod does not undo changes already saved.
