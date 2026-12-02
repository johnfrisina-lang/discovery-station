# Building Discovery Station for KNULLI

## Local Linux build

Requires CMake 3.16+, a C++17 compiler, pkg-config and SDL2 development files.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## GitHub Actions AArch64 cross-build

Pushing to `main` triggers `.github/workflows/build-arm64.yml`. It uses Ubuntu multiarch packages, the AArch64 GNU compiler and ARM64 SDL2 development files, then creates a ZIP in the KNULLI Ports folder layout.

The build intentionally follows the working toolchain and packaging pattern from the KNULLI Game Store project. It does not require SSH or ADB to install the resulting package.

## Runtime validation

A successful build verifies the AArch64 executable and creates an installable candidate ZIP. It does not fully emulate the RG35XX H. The first device test should simply be:

1. Extract the ZIP into the SD card's SHARE partition.
2. Boot KNULLI and launch Discovery Station from Ports.
3. Check display scaling, D-pad movement, face-button mapping and clean exit.

If it fails to launch, we can add diagnostics to the launcher and use the KNULLI log path before resorting to SSH/ADB. No device shell access is required for the normal install/test cycle.
