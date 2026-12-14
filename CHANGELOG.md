# Changelog

## 0.5.3
- Corrected the Demon Key stat identifier used by the experimental bypass.
- **Known broken:** Android runtime testing still reproduced key-balance corruption and chest-state persistence failures.
- Windows x64 build failure remains unresolved.
- Release status: blocked; do not use on a valuable save.
- Added a detailed issue register and stabilization plan in docs/ISSUES-AND-STABILIZATION.md.

## 0.5.2
- Removed temporary writes of large Demon Key and Gold Key balances.
- Added a scoped virtual-key balance through getStat and suppressed matching setStat deductions.
- Runtime testing later showed this design can corrupt key balances and does not reliably persist chest state. This version is not safe for valuable saves.

## 0.5.0
- Added a Golden Chest handler that temporarily supplies Gold Keys (stat 43) during the game's normal opening flow.
- Experimental; not validated for runtime persistence.

## 0.4.4
- Published the source project to GitHub.
- Synchronized project and mod metadata to 0.4.4.
- Kept the chest-cost hook explicitly experimental pending compilation and device testing.

## 0.4.3
- Added multi-platform GitHub Actions build configuration.
- Added Android32 and Windows x64 targets.
