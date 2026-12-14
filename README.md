# Hilo Hack

**Version:** 0.5.5  
**Status:** ANDROID32 DIAGNOSTIC ONLY — chest bypass disabled.

Hilo Hack is a Geode project for Geometry Dash 2.2091 on Android32.

## Target
- Geometry Dash 2.2091 Android32
- Geode 6.0.0

Windows x64 is not a project target.

## Diagnostic behavior
Version 0.5.5 traces the native chest-opening path. It logs stat reads/writes during the synchronous chest handlers, including keys, values, and call-site return addresses. All values and writes are passed through unchanged. It does not bypass costs or modify save data.

The first trace scope cannot capture callbacks that run after the hooked function returns. See [the diagnostic notes](docs/ANDROID32-DIAGNOSTICS.md).

## Safety
- Do not use versions 0.5.1–0.5.3 on a valuable save.
- Use a disposable save and keep an untouched backup.
- This is not a functional no-key chest bypass.
- Compile success is not runtime proof.
- Do not re-enable broad or fabricated-balance stat hooks.

See [the issue register](docs/ISSUES-AND-STABILIZATION.md) and [hook research](docs/HOOK-RESEARCH.md).

## Build
See BUILDING.md. GitHub Actions builds Android32 only.
