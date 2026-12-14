# Building HiloChestLab

This repository contains source code. A .geode package exists only after a successful Android32 Geode build.

## GitHub Actions
Open the repository's Actions tab and select the HiloChestLab workflow. It runs on pushes that change source or build files. Wait for the Android32 build and packaging step to finish, then download the Android artifact from the run.

A successful compile confirms source/API compatibility only; it does not prove the hook works in-game. Back up the save before testing.

## Local build
Requirements: Geode CLI, matching Android32 SDK binaries, CMake, and Android NDK.

```sh
geode sdk install
geode sdk install-binaries -p android32
geode build -p android32
```
