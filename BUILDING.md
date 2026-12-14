# Building HiloChestLab

This repository contains source code. A .geode package exists only after a successful Geode build.

## GitHub Actions
Open the repository's Actions tab and select the HiloChestLab workflow. The workflow also runs on pushes that change source or build files. Wait for Android32 and Windows x64 jobs and the packaging job to finish, then download the artifact from the run.

A successful compile confirms source/API compatibility only; it does not prove the hook works in-game. Back up the save before testing.

## Local build
Requirements: Geode CLI, matching SDK and platform binaries, CMake, and Android NDK for Android.

```sh
geode sdk install
geode sdk install-binaries -p android32
geode build -p android32
```
