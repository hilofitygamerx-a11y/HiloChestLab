# Hilo Hack

**Version:** 0.5.3  
**Status:** BLOCKED / experimental. Do not use on a valuable save.

A Geode project for controlled local testing of Geometry Dash Treasure Room chest-cost behavior.

## Targets
- Geometry Dash 2.2091
- Geode 6.0.0
- Android32 and Windows x64

## Known issues
The Android 0.5.3 runtime test still reproduced the reported key-balance corruption and chest-state persistence failures. Earlier tests also showed keys dropping to zero or increasing unexpectedly. The Windows x64 build has a separate unresolved build failure.

These are known unresolved defects, not cosmetic issues. See [the issue register and stabilization plan](docs/ISSUES-AND-STABILIZATION.md).

## Safety and testing status
- Do not use versions 0.5.1–0.5.3 on a valuable save.
- Keep an untouched backup outside the game's active save location.
- A successful compile is not proof of correct runtime behavior or persistence.
- No release is considered stable until key balances and opened chest state survive a full close/relaunch/save-load test on each platform.

## Build
See BUILDING.md. GitHub Actions builds Android32 and Win64 as separate artifacts.
