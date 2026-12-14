# Changelog

## 0.5.4
- Disabled all experimental chest-cost hooks and global stat interception.
- Prevents the mod from fabricating balances or suppressing currency writes.
- Safe-mode build only; the no-key chest bypass is not active.
- Updated startup log and project metadata.
- Android32 stat mapping, chest-state persistence, and the exact platform-specific cost paths remain under investigation.

## 0.5.3
- Corrected the Demon Key stat identifier used by the experimental bypass.
- Android runtime testing still reproduced currency corruption and chest-state persistence failures.
- Android32 and Windows x64 packages compiled successfully in workflow 49330584161, but runtime behavior was not validated on Windows.
- Release status: blocked; do not use on a valuable save.

## 0.5.2
- Removed temporary writes of large Demon Key and Gold Key balances.
- Added a scoped virtual-key balance through getStat and suppressed matching setStat deductions.
- Runtime testing later showed this design can corrupt key balances and does not reliably persist chest state. This version is not safe for valuable saves.

## 0.5.0
- Added a Golden Chest handler that temporarily supplies Gold Keys (stat 43).
- Experimental; not validated for runtime persistence.

## 0.4.4
- Published the source project to GitHub.
- Synchronized project and mod metadata to 0.4.4.
- Kept the chest-cost hook explicitly experimental pending compilation and device testing.

## 0.4.3
- Added multi-platform GitHub Actions build configuration.
