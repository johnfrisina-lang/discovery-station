# Discovery Station

A native, offline-first game discovery frontend for KNULLI handhelds, initially targeting the Anbernic RG35XX H (H700, AArch64, 640x480).

## Current status

This repository contains the initial native SDL2 application shell and an automated KNULLI Ports package build. The current UI is an early shell using placeholder art and sample entries. KNULLI inventory import, real media loading, persistent taste learning, online catalogue providers and download staging are planned next milestones.

## Design principles

- Native SDL2 application; no browser runtime.
- 640x480 logical canvas, 4:3 layout, D-pad-first navigation.
- Black base with neon cyan, magenta, purple, yellow, and green accents.
- Only two primary areas: **Discover** and **My Taste**.
- Reuse KNULLI's existing scraped metadata and local media wherever possible.
- Offline browsing and local taste data remain usable without a network connection.
- Personal feedback and taste profile remain local by default.
- No download begins without explicit user confirmation.

## Build and install

GitHub Actions builds the application on a native AArch64 runner and packages it in a KNULLI Ports folder layout. This uses the same build approach as the current KNULLI Game Store workflow.

Download the ZIP from the completed GitHub Actions run. Extract its contents directly into the SD card's SHARE partition, preserving the folder structure. The expected result is:

```
SHARE/roms/ports/
├── Discovery Station.sh
└── discovery-station/
    └── discovery-station
```

Then boot KNULLI, open **Ports**, and select **Discovery Station**. See [packaging/INSTALL.txt](packaging/INSTALL.txt).

No SSH or ADB setup is required for normal installation and testing.

This is still a candidate build. A successful compile does not guarantee that every control mapping and display behaviour has been validated on the physical RG35XX H.

## Project layout

- `src/` — SDL2 application.
- `include/discovery_station/` — application headers.
- `packaging/` — KNULLI launcher and installation notes.
- `docs/` — architecture and device test notes.
- `.github/workflows/` — continuous integration build.

## Roadmap

1. Native UI shell and controller navigation.
2. KNULLI gamelist / local inventory reader and media resolver.
3. Local persistent feedback and editable taste weights.
4. Recommendation scoring using local metadata.
5. Online catalogue and media adapters with cache.
6. Trusted-source discovery and confirmation-gated download staging.

## Privacy

The full game inventory, game files, scraped artwork and personal taste profile are intended to stay on the SD card. They are not required in this GitHub repository.
