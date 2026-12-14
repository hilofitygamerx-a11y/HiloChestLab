# Hilo Hack — issue register and stabilization plan

**Audit target:** Geometry Dash 2.2091, Geode 6.0.0, Android32 and Windows x64  
**Current source:** 0.5.4 safe mode  
**Status:** CHEST BYPASS DISABLED — prior experimental implementations remain unsafe.

## Confirmed runtime reports

1. Demon Key balance unexpectedly changed from 47 to 0.
2. A clean save's 51-key balance increased to 710.
3. Android testing reported Orbs changing instead of the intended Keys; the user later reported an Orbs value of 999 and inability to buy items costing more than 999 Orbs.
4. Chests appeared open but did not remain open after save/reload.
5. Prior versions had a Windows inline-hook build failure. The conditional exclusion fixed compilation: workflow 49330584161 compiled both Android32 and Windows x64. This proves compilation only, not Windows runtime behavior.

## Source-level causes and risks

- The previous implementation overrode general `GameStatsManager::getStat(const char*)` and `setStat(const char*, int)` while chest handlers were active.
- That design could affect any nested game operation using the matching stat key, not only the chest's cost check. The store's `purchaseItem` path reads a currency with `getStat`, checks the price, and debits it with `setStat`. This is a confirmed dangerous interaction pattern.
- The code hardcoded `"21"` and `"43"` as Demon/Gold Key stat strings without verifying those exact strings against Android32 2.2091.
- The Win64 decompilation shows the Gold Chest handler uses an opaque string literal for the key balance. Its value was not resolved in this audit. Do not assume it equals `"43"`.
- No literal 999 assignment or cap exists in the old hook source. The exact origin of the observed 999 Orbs behavior remains unknown; it must not be described as a confirmed hard cap in the mod.
- The old hook also refreshed the Gold Keys label using `getStat("43")`, another unverified assumption.
- The previous implementation did not independently verify the chest-unlocked dictionary through serialization and reload.

## Changes in 0.5.4

- Removed the broad `getStat`/`setStat` interception and all active chest hooks.
- This safe-mode fallback is intended to stop the mod from changing currency or chest state. The game handles chest costs and saving normally.
- The no-key chest bypass is intentionally unavailable in 0.5.4. This is not a claim that the original feature has been fixed.

## Further investigation required

1. Obtain and inspect the exact Android32 2.2091 function path for Gold Chest and Demon Chest cost checks.
2. Resolve the Android32 stat strings from the binary rather than guessing numeric IDs.
3. Trace the actual Orbs counter and store purchase path to explain the reported 999 value.
4. Trace the chest-unlocked state from the native open handler through save serialization and load restoration.
5. Compare Android32 and Win64 independently; do not port addresses, offsets, or opaque string assumptions between architectures.
6. Inspect generated Geode bindings and hook signatures for each platform.
7. Review all mod source and build configuration for stale metadata, platform guards, and accidental global hooks.

## Required validation

On a disposable save only:
1. Record Orbs, Demon Keys, Gold Keys, and chest states before loading the mod.
2. With 0.5.4 loaded, verify the mod leaves all counters and shop purchases unchanged.
3. Verify vanilla chest opening and persistence still behave normally.
4. Only after a platform-specific bypass is implemented, test one chest, verify real currency, save, fully close, relaunch, and inspect chest state and rewards.
5. Repeat separately on Android32 and Win64.

## Release gate

No version is considered a working no-key bypass until both chest types preserve rewards and opened state across a full save/reload cycle without changing Orbs, Keys, or store behavior.
