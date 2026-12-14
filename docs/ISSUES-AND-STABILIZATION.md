# Hilo Hack — issue register and stabilization plan

**Audit target:** Geometry Dash 2.2091, Geode 6.0.0, Android32 and Windows x64  
**Current tested build:** 0.5.3 (Android runtime test reported the same failures as earlier builds)  
**Status:** BLOCKED — do not distribute or use on a valuable save.

## Confirmed user-reported failures

1. **Demon Key balance is modified unexpectedly.** Earlier testing changed a balance of 47 keys to 0.
2. **Key balance can inflate.** A clean save opened with the mod enabled changed 51 keys to 710.
3. **Opened chest state does not persist.** Chests that appeared opened were not retained after save/reload.
4. **Windows build failure (diagnosed; patch submitted).** The Win64 compiler rejected `keyCostForSecretChest` because the generated binding defines it inline and Geode forbids hooking inline functions. The source now excludes that hook on Windows while retaining it on Android32. A new Android32 + Win64 workflow run is queued; this patch is not considered verified until the Win64 job passes.
5. **Project metadata is stale.** README and startup log still reported older versions after the package was bumped.

6. **Orbs are being modified instead of the intended Keys (latest Android runtime report).** After the Android32 artifact from workflow 49330584161 built successfully, the user reported that the mod changes Orbs rather than Keys, and chest openings still do not persist after saving/reloading. The exact stat mapping/call path responsible is not established. Treat the current stat interception as invalid until verified against the Android32 2.2091 binary.

## Technical risks found in source review

- The mod globally overrides `GameStatsManager::getStat` and `setStat` for selected key IDs while a chest handler is active. This is broader than a narrowly scoped chest-cost change and can affect nested game code, including reward registration or save preparation.
- The current implementation assumes that returning a virtual balance and suppressing a matching setter is safe. The observed key inflation and loss disprove that assumption.
- **Identifier finding:** the external 2.2091 stats reference maps Demon Keys to stat `21`, Gold Keys to `43`, and Mana Orbs to `14`. Earlier code virtualized `14`, so it was intercepting Mana Orbs rather than Demon Keys. This explains a major source of unintended stat corruption. The `21` mapping has not been validated against the Android32 runtime; the latest report of Orbs changing means it must not be treated as confirmed for this target.
- The Android path previously relied on `keyCostForSecretChest`; the newer path relies on `unlockSecretChest`. A successful compile does not prove that the expected call path is intercepted on-device.
- The Golden Chest path wraps `SecretRewardsLayer::onGoldChest` and globally virtualizes stat `43` during that handler. It has not been demonstrated that this scope is isolated from all nested persistence operations.
- The current source does not implement an independent verification or recovery step for the game's chest-unlocked dictionaries / reward-registration state. Calling the native unlock routine is not proof that the state survives a full save/load cycle.

## Stabilization plan (required order)

1. **Freeze risky releases.** Keep 0.5.1–0.5.3 marked experimental/blocked. Never test on the only copy of a save.
2. **Establish a clean baseline.** Record the real key counters and chest state before loading the mod; compare before/after without saving over the baseline.
3. **Verify identifiers and call paths per platform.** Inspect the 2.2091 Android32 and Win64 implementations for the exact Demon Key and Gold Key stat keys, chest eligibility checks, deduction calls, reward registration, and unlocked-state writes. Do not infer Android behavior from Win64.
4. **Replace global virtual-stat behavior.** Prefer a narrowly scoped hook at the actual cost/eligibility decision, leaving real key stats untouched. Do not return fabricated balances from general-purpose stat accessors.
5. **Preserve native reward flow.** Let the game's original routine perform reward generation and registration; do not manually write chest flags or invent save keys.
6. **Verify persistence.** Test: open one test chest; inspect rewards and real key counters; save; fully close the game; relaunch; load the same local save; confirm both reward and chest state. Repeat with a separate test save for each chest type.
7. **Validate platform builds separately.** Require Android32 and Win64 compile success, inspect build logs, and then perform runtime tests on both platforms.
8. **Release gate.** Only mark a version stable after all tests pass. If any test fails, keep the release blocked and preserve logs plus before/after observations.

## Release status

No code-only or compile-only change is considered a fix. The three runtime failures remain unresolved until the full save/reload tests above pass.
