# Hilo Hack

**Version:** 0.6.0  
**Status:** EXPERIMENTAL — Android32 only.

Hilo Hack targets Geometry Dash 2.2091 on Android32 with Geode 6.1.0.

## What 0.6.0 changes

- Adds a scoped temporary Demon Key balance around the native Demon Chest handler.
- Adds a separate scoped temporary Gold Key balance around the native Golden Chest handler.
- Restores the exact original balance immediately after each native handler returns.
- Refreshes the corresponding key label after restoration.
- Does not hook general-purpose `getStat` or `setStat` functions.
- Does not touch Orbs or shop purchase logic.

The stat identifiers used are `21` for Demon Keys and `43` for Gold Keys, based on public 2.2091 source references. The ARM32 runtime behavior still requires in-game validation.

## Test carefully

This is an experimental build, not a verified release. Use a disposable save and keep an untouched backup. Test one Demon Chest and one Golden Chest separately. Record both key balances and Orbs before and after; then save, fully close the game, relaunch, and check whether each chest remains open.

A successful compile proves only that the mod builds. It does not prove that rewards or chest state persist correctly at runtime.

## Target

- Geometry Dash 2.2091 Android32
- Geode 6.1.0
- No Windows build target

## Build

See [BUILDING.md](BUILDING.md). GitHub Actions builds Android32 only.
