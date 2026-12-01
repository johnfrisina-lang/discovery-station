# Discovery Station

A native, offline-first game discovery frontend for KNULLI handhelds, initially targeting the Anbernic RG35XX H (640x480, 4:3).

## Current status

This is the initial native application foundation. The first milestone is a controller-driven SDL2 shell with the approved Discover / My Taste information architecture. Online catalogue providers, recommendation learning, download staging, and KNULLI inventory import are planned modules, not yet implemented.

## Design principles

- Native SDL2 application; no browser runtime.
- 640x480 logical canvas, 4:3 layout, D-pad-first navigation.
- Black base with neon cyan, magenta, purple, yellow, and green accents.
- Only two primary areas: **Discover** and **My Taste**.
- Reuse KNULLI's existing scraped metadata and local media wherever possible.
- Offline browsing and local taste data remain usable without a network connection.
- Personal feedback and taste profile remain local by default.
- No download begins without explicit user confirmation.

## Build

See [BUILDING.md](BUILDING.md).

## Project layout

- `src/` — SDL2 application.
- `include/discovery_station/` — application headers.
- `assets/` — application-owned visual assets (currently minimal).
- `docs/` — architecture and device test notes.
- `.github/workflows/` — continuous integration build.

## Roadmap

1. Native UI shell and controller navigation.
2. KNULLI gamelist / local inventory reader and media resolver.
3. Local persistent feedback and editable taste weights.
4. Recommendation scoring using local metadata.
5. Online catalogue and media adapters with cache.
6. Trusted-source discovery and confirmation-gated download staging.

## Licensing

The project is currently marked as proprietary while its architecture and third-party data-source choices are being established. Do not redistribute scraped game assets, copyrighted game files, or metadata dumps without checking their licences and rights.
