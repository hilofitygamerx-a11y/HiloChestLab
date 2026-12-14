# Hilo Hack — issue register and stabilization plan

**Audit target:** Geometry Dash 2.2091, Geode 6.1.0, Android32  
**Current source:** 0.6.0 experimental scoped chest bypass  
**Status:** BUILD/TEST CANDIDATE — runtime behavior not yet verified.

## Historical runtime reports

1. Demon Key balance unexpectedly changed from 47 to 0.
2. A clean save's 51-key balance increased to 710.
3. Earlier Android testing reported Orbs changing instead of the intended Keys, including an Orbs value of 999 and shop purchase problems.
4. Chests appeared open but did not remain open after save/reload.

These reports concern earlier builds. They are reasons to keep testing isolated and do not prove that 0.6.0 has the same behavior.

## Findings used for 0.6.0

- Public Geometry Dash 2.2091 source references identify stat `21` as Demon Keys in the normal chest handler.
- Public Geometry Dash 2.2091 source references identify stat `43` as Gold Keys in the Golden Chest handler.
- A public chest-bypass implementation uses those same two identifiers, but its Golden Chest restoration writes the saved value to stat `21` instead of `43`. Hilo Hack 0.6.0 restores stat `43` after the Golden Chest handler.
- The 2.2091 Win64 decompilation shows `recountSpecialStats` processes saved Treasure Room chest records and validates them against key totals. A public GeodeMenu release note records a fix for chests opened with its bypass not saving; its bypass source suppresses `recountSpecialStats` while the bypass is enabled.
- These source references support the implementation strategy, but the Android32 runtime path and persistence still need direct testing.

## Changes in 0.6.0

- Removed the broad diagnostic hooks on general-purpose `GameStatsManager::getStat` and `setStat`.
- Added a scoped temporary balance of `999999` for Demon Keys (stat `21`) only while the native Demon Chest handler runs.
- Added a separate scoped temporary balance of `999999` for Gold Keys (stat `43`) only while the native Golden Chest handler runs.
- Restores the exact original stat value immediately after each native handler returns.
- Refreshes the matching key label after restoration.
- Does not hook or alter Orbs, general store purchases, or general-purpose stat accessors.
- After the bypass is used once, skips `recountSpecialStats` on future loads to preserve opened chest records.

## Remaining risks

- The stat identifiers are supported by public 2.2091 source references, but the Android32 runtime has not yet been independently verified through a live test.
- Skipping `recountSpecialStats` also prevents its normal recalculation of other derived currency, shard, and achievement-related totals. This is a deliberate persistence workaround and a tradeoff, not a side-effect-free change.
- A successful compile does not prove that the game accepted the chest or saved the unlocked state.
- A crash during a handler may interrupt the normal restoration path.

## Required test

Use a disposable save and keep an untouched backup.

1. Record Orbs, Demon Keys, Gold Keys, and both chest states.
2. Open exactly one Demon Chest.
3. Confirm Demon Keys return to the same number and Orbs/Gold Keys remain unchanged.
4. Save, fully close Geometry Dash, relaunch, and confirm the Demon Chest remains open.
5. Repeat separately with exactly one Golden Chest.
6. Confirm Gold Keys return to the same number and Demon Keys/Orbs remain unchanged.
7. Save, fully close, relaunch, and confirm the Golden Chest remains open.
8. Check that normal shop purchases and currency displays still work.

## Release gate

Do not call 0.6.0 verified until both chest types pass the full balance, reward, and save/reload checks on Android32. If either test changes Orbs, either key balance unexpectedly, or chest persistence, stop testing on that save and share the Geode log.
