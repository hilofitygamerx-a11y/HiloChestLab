# Prepare the Geode SDK

This repository does not include the Geode SDK. Install the official Geode CLI, then run:

```sh
geode sdk install
geode sdk install-binaries -p android32
```

Configure a compatible Android NDK and verify GEODE_SDK points to the SDK directory. The Termux build path is not officially guaranteed; a hosted Linux/Windows build is preferred.
