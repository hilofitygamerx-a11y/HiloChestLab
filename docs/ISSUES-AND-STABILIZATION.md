# Hilo Hack — issue register and stabilization plan

**Audit target:** Geometry Dash 2.2091, Geode 6.0.0, Android32  
**Current source:** 0.5.5 diagnostic-only  
**Status:** CHEST BYPASS DISABLED — tracing only.

## Confirmed runtime reports

1. Demon Key balance unexpectedly changed from 47 to 0.
2. A clean save's 51-key balance increased to 710.
3. Android testing reported Orbs changing instead of the intended Keys; the user later reported an Orbs value of 999 and inability to buy items costing more than 999 Orbs.
4. Chests appeared open but did not remain open after save/reload.

## Source-level findings and risks

- The earlier implementation overrode general `GameStatsManager::getStat(const char*)` and `setStat(const char*, int)` while chest handlers were active.
- That design could affect any nested game operation using the matching stat key, not only the chest cost check.
- The earlier source used fabricated reads and discarded writes for assumed stat keys. It also forced `keyCostForSecretChest` to zero.
- The old code contains no literal assignment of 999. The exact origin of the reported 999 Orbs behavior remains unknown.
- The RAII `ScopedFlag` restores its prior value on normal scope exit; a flag leak is not established by the source reviewed so far.
- Android32 stat identifiers, exact call paths, and chest-state serialization remain unverified.

## Changes in 0.5.5

- Replaced the disabled placeholder with diagnostic-only hooks for `getStat`, `setStat`, `unlockSecretChest`, and `onGoldChest`.
- Stat reads return the original value unchanged.
- Stat writes are forwarded to the original method unchanged.
- Logs include stat key, value, and call-site return address while a synchronous chest handler is active.
- No fabricated balances, write suppression, cost override, or reward modification is enabled.

## Diagnostic limitation

The current trace scope only captures stat calls made synchronously before the hooked chest handler returns. Asynchronous callbacks after return are not yet captured. The logged caller address is not a resolved function name.

## Required validation

1. Use a disposable save and keep an untouched backup.
2. Record Orbs, Demon Keys, Gold Keys, and chest states before testing.
3. Open one Demon Chest and one Gold Chest with real keys.
4. Save, fully close the game, relaunch, and inspect the chest states.
5. Export the Geode log and inspect all `[HiloTrace]` entries.
6. Only after Android32 call paths and serialization are understood should a narrow cost-check hook be considered.

## Release gate

No version is considered a working no-key bypass until both chest types preserve rewards and opened state across a full save/reload cycle without changing Orbs, Keys, or store behavior.
