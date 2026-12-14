# Hilo Hack — Android32 diagnostic build

**Version:** 0.5.5  
**Target:** Geometry Dash 2.2091 Android32 / Geode 6.1.0  
**Status:** DIAGNOSTIC ONLY — no chest bypass.

## What this build does

- Keeps the game's original `getStat` return values unchanged.
- Passes every `setStat` write to the original game function unchanged.
- Logs entry and return for `GameStatsManager::unlockSecretChest` and `SecretRewardsLayer::onGoldChest`.
- While either synchronous chest handler is on the call stack, logs each nested `getStat` and `setStat` with the key, value, and call-site return address.
- Does not fabricate balances, discard writes, alter chest costs, or change reward processing.

## Important limitation

The trace scope ends when the hooked native function returns. A later asynchronous callback will not be included in this first pass. The `caller` field is a return address, not a demangled function name; symbolizing it requires matching Android32 symbols/build data. This build does not claim to identify asynchronous work yet.

## Test procedure

1. Use a disposable save and keep a separate backup.
2. Record Orbs, Demon Keys, Gold Keys, and chest states before testing.
3. Open one Demon Chest and one Gold Chest using real keys.
4. Save, fully close Geometry Dash, relaunch, and check the chest states.
5. Export the Geode log and share it for analysis.

Do not test on a valuable save. A successful compile is not proof of runtime correctness. No no-key behavior is enabled.
