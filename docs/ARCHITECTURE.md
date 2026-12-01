# Architecture notes

## Runtime

The frontend is a native C++17 / SDL2 executable. It uses a fixed 640x480 logical canvas and controller events; rendering is deliberately independent from catalogue and persistence layers.

## Planned modules

- **Platform adapter:** resolve KNULLI paths and launch/runtime environment.
- **Local inventory:** parse gamelist XML and local game files; use existing scrape art/video paths.
- **Media resolver:** prefer locally scraped media, then cached online media.
- **Catalogue providers:** retrieve metadata for titles not present locally.
- **Taste store:** local-only feedback and editable preference weights.
- **Recommendation engine:** deterministic local scoring across genre, mechanics, narrative, theme, developer/publisher, era, and platform.
- **Source discovery:** enumerate trusted source offers and require explicit confirmation before staging.
- **Cache/sync:** online refresh where connected; offline browsing from cached data.

## Data ownership

Local library metadata and feedback should remain on-device by default. The application must not upload personal play history or taste data to third parties as a condition of use.

## Inventory matching

A game title may have multiple regional or platform editions. Recommendations should group these into one conceptual title while preserving each installed edition and its actual path in the local inventory.
