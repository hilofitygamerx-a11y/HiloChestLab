# Changelog

## 0.5.2
- Removed temporary writes of large Demon Key and Gold Key balances.
- Chest-opening routines now receive a scoped virtual key balance through getStat, while matching setStat deductions are ignored.
- Added scoped restoration so the bypass ends even if the opening routine exits early.
- Requires Android32 and Windows x64 builds plus in-game save/load testing.

## 0.5.0
- Added a Golden Chest handler that temporarily supplies Gold Keys (stat 43) during the game's normal opening flow, then restores the original balance.
- Keeps the existing Demon Key bypass behavior.
- Requires Android32 and Windows x64 builds plus in-game testing.

## 0.4.4
- Published the source project to GitHub.
- Synchronized project and mod metadata to 0.4.4.
- Kept the chest-cost hook explicitly experimental pending compilation and device testing.

## 0.4.3
- Added multi-platform GitHub Actions build configuration.
- Added Android32 and Windows x64 targets.
