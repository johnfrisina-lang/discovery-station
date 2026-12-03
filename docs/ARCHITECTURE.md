# Architecture

## Runtime

Native C++17 / SDL2, fixed 640x480 logical canvas, controller-first input.

## Local catalogue

The app reads each `/userdata/roms/<system>/gamelist.xml` file, skips hidden support entries, verifies the referenced game/data path exists, and resolves local image/thumbnail/video/marquee paths relative to the system directory. Only the three currently visible game images are decoded into SDL textures.

## Discovery views

- For You: local recommendation ranking.
- Browse A–Z: vertical alphabetical game index; a selected entry expands into a horizontal three-card strip.
- My Taste: manual category weights.

## Recommendation model

Five preference categories are matched against title, genre, description, developer/publisher and release year. Manual weights determine category importance. Enjoyed/Disliked feedback adjusts inferred category weights; Interested/Maybe add smaller signals. Explicitly Played, Enjoyed or Disliked titles are removed from the fresh recommendation pool. Metadata ratings and play counts contribute secondary quality/novelty adjustments. The score and reason are computed locally and refreshed when feedback or slider values change.

The present candidate pool is the installed local gamelist. A future online catalogue can extend it to games not installed without uploading the user's personal profile.

## Data ownership

Local gamelists, game paths, media, feedback and taste weights remain on-device. The app does not upload personal play history or the taste profile.
