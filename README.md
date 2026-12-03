# Discovery Station

A native, offline-first game discovery frontend for KNULLI handhelds, initially targeting the Anbernic RG35XX H (H700, AArch64, 640x480).

## Local game and media integration

The app reads EmulationStation/KNULLI `gamelist.xml` files from `/userdata/roms/<system>/gamelist.xml`. It resolves relative `image` and `thumbnail` media paths against each platform folder and displays the scraped still images on game cards. Only currently visible card images are decoded and held in memory.

The current Discover screen is a view of games listed as installed in your local KNULLI gamelists. It is not yet the online catalogue of unowned games. Video preview playback and the online recommendation catalogue are separate later milestones.

## Design principles

- Native SDL2 application, no browser runtime.
- 640x480 logical canvas, 4:3 layout, D-pad-first navigation.
- Black base with neon cyan, magenta, purple, yellow and green accents.
- Two primary areas: **Discover** and **My Taste**.
- Reuse scraped local metadata and media; do not upload game inventory or assets to GitHub.
- Offline browsing and local taste data remain available without a network connection.
- Personal feedback and taste profile remain local by default.
- No download begins without explicit user confirmation.

## Build and install

GitHub Actions builds on a native AArch64 runner and packages the app in KNULLI Ports layout. Download the ZIP from a completed Actions run and extract it into the SD card's SHARE partition, preserving the folders. Launch **Ports → Discovery Station**.

## Privacy

The full game inventory, game files, scraped artwork and personal taste profile stay on the SD card. They are not required in this GitHub repository.
