# RG35XX H / KNULLI device test checklist

Target profile: Anbernic RG35XX H, H700 ARM64, KNULLI, 640x480 logical resolution.

- [ ] Confirm build against the target KNULLI release/runtime ABI.
- [ ] Confirm SDL2 video backend works on device.
- [ ] Confirm scaling and aspect ratio.
- [ ] Confirm D-pad and analog events.
- [ ] Confirm A/B/X/Y mapping; do not assume SDL button labels match shell labels.
- [ ] Confirm clean exit through Back and system quit.
- [ ] Confirm no input repeat or focus trap.
- [ ] Confirm audio initialisation once audio is introduced.
- [ ] Confirm app launcher/packaging conventions.
- [ ] Confirm local game-list and media paths.
