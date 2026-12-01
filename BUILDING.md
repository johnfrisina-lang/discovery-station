# Building Discovery Station

## Dependencies

- CMake 3.20+
- C++17 compiler
- SDL2 development package

On Debian/Ubuntu:

```sh
sudo apt-get install cmake g++ libsdl2-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Run on a desktop:

```sh
./build/discovery-station
```

## ARM64 cross-build

The GitHub Actions workflow currently compiles an AArch64 Linux binary using the Ubuntu ARM64 runner and SDL2 development package. This is a useful architecture/build smoke test, **not yet a KNULLI-certified binary**.

KNULLI compatibility must be confirmed against the target firmware's runtime ABI, SDL2 version, graphics/audio environment, and packaging/launcher conventions. Do not copy the CI binary to the device and assume it is ready until the device test has passed.

## Device deployment checklist

1. Confirm the exact KNULLI release and target runtime libraries.
2. Build against a matching sysroot/toolchain where required.
3. Package the executable and launcher in the KNULLI-supported application/ports structure.
4. Copy to the SD card and verify executable permissions.
5. Test display mode, controller mapping, audio initialisation, and clean exit.
6. Verify A/B actions with the device's actual input mapping.
