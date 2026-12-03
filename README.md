# Discovery Station

A native, offline-first game discovery frontend for KNULLI handhelds, initially targeting the Anbernic RG35XX H (H700, AArch64, 640x480).

## Current build

The app reads KNULLI/EmulationStation `gamelist.xml` files from `/userdata/roms/<system>/gamelist.xml`, resolves their local image and thumbnail paths, and displays scraped still artwork from the SD card.

Discover contains two views:
- **For You** ranks local titles by a recommendation score, with matching reasons shown on each card.
- **Browse A–Z** is a compact vertical alphabetical index. Selecting a title opens the horizontal card strip.

The recommendation score uses five editable weights (Adventure, Story/Narrative, Puzzle/Mystery, Sci-Fi/Speculative, Classic/Retro), metadata genre/description/name, scraper rating, and the user's local feedback. Enjoyed/Disliked feedback adjusts inferred category weights for other games; Interested/Maybe add smaller positive signals; Played/Enjoyed/Disliked titles are not repeated as fresh recommendations.

**Scope note:** the current recommendation candidate pool is the games installed in the local KNULLI gamelists. Online discovery of unowned titles, online metadata refresh, and video playback are not yet implemented.

## Controls

The face-button SDL mapping is adjusted for the RG35XX H/KNULLI physical labels:
- D-pad: navigate.
- **B:** confirm / interested / expand selected A–Z entry; reset selected taste weight on My Taste.
- **A:** back; on For You it records Disliked.
- **X:** Maybe.
- **Y:** Played.
- **L2:** Enjoyed.
- **L1 / R1:** My Taste / Discover.
- **Start:** switch For You / Browse A–Z.
- **Select:** quit.

On My Taste, Up from the first slider returns to Discover. Left/Right adjusts the selected preference and the For You ranking is recalculated immediately.

## Build and install

GitHub Actions builds on a native AArch64 runner and packages the application in KNULLI Ports layout. Download the ZIP from a completed Actions run and extract it into the SD card's SHARE partition, preserving the folders. Launch **Ports → Discovery Station**.

## Privacy

The full game inventory, game files, scraped artwork and personal taste profile stay on the SD card. They are not required in this GitHub repository.
