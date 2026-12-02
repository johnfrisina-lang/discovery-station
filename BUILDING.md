# Building Discovery Station for KNULLI

## Build environment

The CI workflow uses the same approach as the current KNULLI Game Store build: a native AArch64 GitHub Actions runner (`ubuntu-22.04-arm`) with SDL2 development packages installed for that architecture.

This avoids cross-architecture package resolution and produces an ARM64 binary directly. It also means the build does not require SSH or ADB access to the handheld.

## Local desktop build

Requires CMake 3.16+, a C++17 compiler, pkg-config and SDL2 development files.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## GitHub Actions build

Pushing to `main` triggers `.github/workflows/build-arm64.yml`. The workflow:

1. Verifies the runner is AArch64.
2. Installs CMake, Ninja, pkg-config, GCC and SDL2.
3. Configures and compiles Discovery Station.
4. Verifies that the executable is an AArch64 ELF.
5. Packages the executable and KNULLI launcher into a ZIP with the correct Ports folder structure.
6. Uploads the ZIP and SHA-256 checksum as workflow artifacts.

## Device validation

A successful CI build confirms compilation and package layout. It does not fully emulate the RG35XX H. The user test is limited to copying the ZIP to the SD card and launching it from Ports. If the app fails to start, add diagnostics to the launcher and package before asking for manual device-shell access.
