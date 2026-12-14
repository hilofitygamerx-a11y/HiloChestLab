# Hilo Hack

**Version:** 0.5.4  
**Status:** SAFE MODE — chest bypass disabled.

Hilo Hack is a Geode project for Geometry Dash 2.2091. This build deliberately has no active chest-cost or currency hooks.

## Targets
- Geometry Dash 2.2091
- Geode 6.0.0
- Android32 and Windows x64

## Why the chest bypass is disabled
Earlier experimental hooks intercepted the general `GameStatsManager::getStat` and `setStat` methods. Android runtime testing reported Orbs being changed, unexpected key balances, and opened chests not surviving save/reload. The exact Android32 stat identifiers, function path, and chest-state serialization have not yet been verified.

Version 0.5.4 removes those unsafe hooks. It should not alter Keys, Orbs, shop purchases, or chest state. Since the bypass is disabled, the game uses its normal chest costs and normal save behavior.

## Testing status
- Do not use versions 0.5.1–0.5.3 on a valuable save.
- 0.5.4 is a safe-mode diagnostic build, not a functional no-key chest bypass.
- Keep an untouched backup outside the game's active save location.
- Compile success is not runtime proof. Validate Android32 and Win64 separately.
- No chest bypass will be re-enabled until its cost check and save path are verified per platform.

See [the issue register](docs/ISSUES-AND-STABILIZATION.md) and [hook research](docs/HOOK-RESEARCH.md).

## Build
See BUILDING.md. GitHub Actions builds Android32 and Win64 as separate artifacts.
