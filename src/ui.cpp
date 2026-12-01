#include "discovery_station/ui.hpp"

namespace discovery_station::ui {
namespace {

void fill(SDL_Renderer* renderer, SDL_Rect rect, SDL_Color colour) {
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderFillRect(renderer, &rect);
}

void outline(SDL_Renderer* renderer, SDL_Rect rect, SDL_Color colour) {
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderDrawRect(renderer, &rect);
}

} // namespace

// Placeholder block glyphs keep the initial shell dependency-light. A bitmap font and
// proper pixel-art panels will replace these in the next UI pass.
void draw_text_stub(SDL_Renderer* renderer, int x, int y, const char* text, int scale,
                    SDL_Color colour) {
    if (!text) return;
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    int cursor = x;
    for (const char* p = text; *p; ++p) {
        if (*p != ' ') {
            SDL_Rect glyph{cursor, y, 4 * scale, 6 * scale};
            SDL_RenderDrawRect(renderer, &glyph);
        }
        cursor += 6 * scale;
    }
}

void draw_discover(SDL_Renderer* renderer, int selected_card) {
    const SDL_Color cyan{0, 235, 255, 255};
    const SDL_Color magenta{255, 40, 190, 255};
    const SDL_Color purple{130, 70, 255, 255};
    const SDL_Color yellow{255, 220, 40, 255};
    const SDL_Color muted{120, 125, 155, 255};

    fill(renderer, SDL_Rect{14, 12, 612, 34}, SDL_Color{18, 18, 34, 255});
    draw_text_stub(renderer, 26, 24, "DISCOVERY STATION", 2, cyan);
    draw_text_stub(renderer, 26, 62, "DISCOVER", 2, cyan);
    draw_text_stub(renderer, 150, 62, "MY TASTE", 2, muted);
    fill(renderer, SDL_Rect{20, 88, 78, 3}, cyan);

    draw_text_stub(renderer, 24, 108, "PICKS FOR YOU", 2, yellow);
    const SDL_Color borders[3] = {cyan, magenta, purple};
    const char* names[3] = {"ANALOG DREAMS", "THE LAST SIGNAL", "NEON DUNGEON"};
    const char* genres[3] = {"ADVENTURE / STORY", "PUZZLE / SCI-FI", "ACTION / ARCADE"};
    for (int i = 0; i < 3; ++i) {
        const int x = 20 + i * 204;
        SDL_Rect card{x, 138, 188, 266};
        fill(renderer, card, SDL_Color{17, 18, 32, 255});
        outline(renderer, SDL_Rect{x - 1, 137, 190, 268},
                i == selected_card ? yellow : borders[i]);
        fill(renderer, SDL_Rect{x + 9, 147, 170, 150},
             SDL_Color{static_cast<Uint8>(22 + i * 12),
                       static_cast<Uint8>(12 + i * 4),
                       static_cast<Uint8>(42 + i * 14), 255});
        // Abstract pixel-art motif pending real KNULLI scrape media integration.
        for (int p = 0; p < 5; ++p) {
            fill(renderer, SDL_Rect{x + 22 + p * 27, 175 + (p % 2) * 20, 16, 16},
                 borders[i]);
        }
        draw_text_stub(renderer, x + 10, 310, names[i], 2, SDL_Color{240, 240, 255, 255});
        draw_text_stub(renderer, x + 10, 336, genres[i], 1, muted);
        draw_text_stub(renderer, x + 10, 370, "UNOWNED  /  DETAILS >", 1, yellow);
    }

    draw_text_stub(renderer, 24, 423, "A: INTERESTED   X: MAYBE   Y: PLAYED", 1, cyan);
    draw_text_stub(renderer, 24, 438, "RATING AND FEEDBACK WILL BE STORED LOCALLY", 1, muted);
}

void draw_my_taste(SDL_Renderer* renderer) {
    const SDL_Color cyan{0, 235, 255, 255};
    const SDL_Color magenta{255, 40, 190, 255};
    const SDL_Color purple{130, 70, 255, 255};
    const SDL_Color yellow{255, 220, 40, 255};
    const SDL_Color green{80, 255, 140, 255};

    fill(renderer, SDL_Rect{14, 12, 612, 34}, SDL_Color{18, 18, 34, 255});
    draw_text_stub(renderer, 26, 24, "DISCOVERY STATION", 2, cyan);
    draw_text_stub(renderer, 26, 62, "DISCOVER", 2, SDL_Color{120, 125, 155, 255});
    draw_text_stub(renderer, 150, 62, "MY TASTE", 2, cyan);
    fill(renderer, SDL_Rect{146, 88, 90, 3}, cyan);
    draw_text_stub(renderer, 24, 112, "YOUR TASTE PROFILE", 2, yellow);
    draw_text_stub(renderer, 24, 145, "ADVENTURE", 1, cyan);
    draw_text_stub(renderer, 24, 190, "STORY / NARRATIVE", 1, magenta);
    draw_text_stub(renderer, 24, 235, "PUZZLE / MYSTERY", 1, purple);
    draw_text_stub(renderer, 24, 280, "SCI-FI / SPECULATIVE", 1, green);
    draw_text_stub(renderer, 24, 325, "CLASSIC / RETRO", 1, yellow);

    const int values[] = {78, 64, 52, 82, 70};
    const SDL_Color colours[] = {cyan, magenta, purple, green, yellow};
    for (int i = 0; i < 5; ++i) {
        SDL_Rect track{220, 142 + i * 45, 330, 12};
        fill(renderer, track, SDL_Color{35, 35, 55, 255});
        fill(renderer, SDL_Rect{220, 142 + i * 45, values[i] * 3, 12}, colours[i]);
        outline(renderer, track, SDL_Color{85, 90, 120, 255});
    }
    draw_text_stub(renderer, 24, 388, "PROFILE IS A LOCAL STARTING POINT - EDITABLE IN NEXT PASS", 1,
                   SDL_Color{145, 150, 175, 255});
    draw_text_stub(renderer, 24, 414, "LIKED / DISLIKED FEEDBACK WILL REFINE THESE WEIGHTS", 1, cyan);
}

} // namespace discovery_station::ui
