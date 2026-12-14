# Chest hook research — Geometry Dash 2.2091

## Current target
- Geometry Dash 2.2091
- Geode 6.1.0
- Android32 only

## Stat identifiers

Public 2.2091 source references identify:
- Demon Keys: stat `21`
- Gold Keys: stat `43`
- Mana Orbs: stat `14`

The 2.2091 OpenDash source identifies stat `21` in `SecretRewardsLayer::onSelectItem` and stat `43` in `SecretRewardsLayer::onGoldChest`. A public Geode chest-bypass implementation also uses `21` and `43`, but contains a Golden Chest restore typo: it writes the saved Gold Key balance to stat `21` rather than stat `43`.

These references support the identifiers, but they are not a substitute for live Android32 validation. Never use stat `14` for Demon Keys; that identifier is associated with Mana Orbs.

## Native chest flow

The native chest handlers should continue to perform reward generation, reward registration, chest-state updates, and save-data writes. Hilo Hack should only make the key-cost check pass temporarily, then restore the user's original balance.

## 0.6.0 implementation

- `SecretRewardsLayer::onSelectItem` is wrapped with a temporary value for stat `21`.
- `SecretRewardsLayer::onGoldChest` is wrapped separately with a temporary value for stat `43`.
- Each wrapper restores the exact saved value immediately after the original native handler returns.
- The matching UI label is refreshed after restoration.
- General-purpose `getStat` and `setStat` are no longer hooked.
- Orbs and store purchase paths are not intentionally modified.

## Platform confidence

The public 2.2091 source and public mod reference support the stat identifiers and handler strategy. They do not establish that every Android32 runtime detail matches Windows or another platform. The build is therefore an experimental test candidate, not a verified release.

## Required validation

Use a disposable save and an untouched backup. Test one Demon Chest and one Golden Chest separately. For each:
1. Record both key balances, Orbs, and chest state.
2. Open one chest.
3. Confirm only the intended chest opened and the original key balances were restored.
4. Save, fully close the game, relaunch, and confirm the opened state persists.
5. Confirm shop purchases and Orbs still behave normally.

Do not ship as verified until all checks pass on Geometry Dash 2.2091 Android32 with Geode 6.1.0.
