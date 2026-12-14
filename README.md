# Hilo Hack

**Version:** 0.5.2  
**Status:** experimental; automated build and in-game save/load testing are required for each update.

A Geode project for controlled local testing of Geometry Dash Treasure Room chest-cost behavior.

## Targets
- Geometry Dash 2.2091
- Geode 6.0.0
- Android32 and Windows x64

## Experimental behavior
- Secret Chests: Android uses the zero-cost hook. Windows uses a scoped virtual Demon Key balance during the original unlock routine.
- Golden Chests: the original opening handler receives a scoped virtual Gold Key balance.
- The mod no longer writes temporary large values into the saved Demon Key or Gold Key stats. Matching deductions are ignored only while the relevant chest-opening routine is running.

A successful build does not prove runtime behavior. Test on a separate backed-up local save and verify rewards, key balances, closing/reopening the game, and cloud save/load.

## Build
See BUILDING.md. GitHub Actions builds Android32 and Win64 as separate artifacts.

## Save warning
Keep an untouched backup of the Geometry Dash save before testing. Opening chests can permanently record rewards and chest state. Disabling the mod does not undo changes already saved.
