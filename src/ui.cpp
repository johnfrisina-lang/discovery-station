#include "discovery_station/ui.hpp"

#include <array>
#include <cctype>
#include <cstdint>
#include <string>
#include <algorithm>

namespace discovery_station::ui {
namespace {

using Glyph = std::array<std::uint8_t, 7>;

// Compact 4x7 pixel font. The left-most pixel is bit 3 of each row.
// Keeping the font in the executable avoids SDL_ttf or external font files
// on the handheld.
Glyph glyph_for(char input) {
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(input)));
    switch (c) {
    case 'A': return {0b0110,0b1001,0b1001,0b1111,0b1001,0b1001,0b1001};
    case 'B': return {0b1110,0b1001,0b1001,0b1110,0b1001,0b1001,0b1110};
    case 'C': return {0b0111,0b1000,0b1000,0b1000,0b1000,0b1000,0b0111};
    case 'D': return {0b1110,0b1001,0b1001,0b1001,0b1001,0b1001,0b1110};
    case 'E': return {0b1111,0b1000,0b1000,0b1110,0b1000,0b1000,0b1111};
    case 'F': return {0b1111,0b1000,0b1000,0b1110,0b1000,0b1000,0b1000};
    case 'G': return {0b0111,0b1000,0b1000,0b1011,0b1001,0b1001,0b0111};
    case 'H': return {0b1001,0b1001,0b1001,0b1111,0b1001,0b1001,0b1001};
    case 'I': return {0b1111,0b0110,0b0110,0b0110,0b0110,0b0110,0b1111};
    case 'J': return {0b0011,0b0001,0b0001,0b0001,0b1001,0b1001,0b0110};
    case 'K': return {0b1001,0b1010,0b1100,0b1100,0b1010,0b1010,0b1001};
    case 'L': return {0b1000,0b1000,0b1000,0b1000,0b1000,0b1000,0b1111};
    case 'M': return {0b1001,0b1111,0b1111,0b1001,0b1001,0b1001,0b1001};
    case 'N': return {0b1001,0b1101,0b1101,0b1011,0b1011,0b1011,0b1001};
    case 'O': return {0b0110,0b1001,0b1001,0b1001,0b1001,0b1001,0b0110};
    case 'P': return {0b1110,0b1001,0b1001,0b1110,0b1000,0b1000,0b1000};
    case 'Q': return {0b0110,0b1001,0b1001,0b1001,0b1011,0b1010,0b0101};
    case 'R': return {0b1110,0b1001,0b1001,0b1110,0b1010,0b1001,0b1001};
    case 'S': return {0b0111,0b1000,0b1000,0b0110,0b0001,0b0001,0b1110};
    case 'T': return {0b1111,0b0110,0b0110,0b0110,0b0110,0b0110,0b0110};
    case 'U': return {0b1001,0b1001,0b1001,0b1001,0b1001,0b1001,0b0110};
    case 'V': return {0b1001,0b1001,0b1001,0b1001,0b1001,0b0110,0b0110};
    case 'W': return {0b1001,0b1001,0b1001,0b1111,0b1111,0b1111,0b1001};
    case 'X': return {0b1001,0b1001,0b0110,0b0110,0b0110,0b1001,0b1001};
    case 'Y': return {0b1001,0b1001,0b0110,0b0110,0b0110,0b0110,0b0110};
    case 'Z': return {0b1111,0b0001,0b0010,0b0110,0b1000,0b1000,0b1111};
    case '0': return {0b0110,0b1001,0b1011,0b1101,0b1001,0b1001,0b0110};
    case '1': return {0b0010,0b0110,0b0010,0b0010,0b0010,0b0010,0b0111};
    case '2': return {0b1110,0b0001,0b0001,0b0110,0b1000,0b1000,0b1111};
    case '3': return {0b1110,0b0001,0b0001,0b0110,0b0001,0b0001,0b1110};
    case '4': return {0b1001,0b1001,0b1001,0b1111,0b0001,0b0001,0b0001};
    case '5': return {0b1111,0b1000,0b1000,0b1110,0b0001,0b0001,0b1110};
    case '6': return {0b0111,0b1000,0b1000,0b1110,0b1001,0b1001,0b0110};
    case '7': return {0b1111,0b0001,0b0010,0b0010,0b0100,0b0100,0b0100};
    case '8': return {0b0110,0b1001,0b1001,0b0110,0b1001,0b1001,0b0110};
    case '9': return {0b0110,0b1001,0b1001,0b0111,0b0001,0b0001,0b1110};
    case ':': return {0b0000,0b0110,0b0110,0b0000,0b0110,0b0110,0b0000};
    case '.': return {0b0000,0b0000,0b0000,0b0000,0b0000,0b0110,0b0110};
    case ',': return {0b0000,0b0000,0b0000,0b0000,0b0110,0b0110,0b0100};
    case '-': return {0b0000,0b0000,0b0000,0b1111,0b0000,0b0000,0b0000};
    case '/': return {0b0001,0b0001,0b0010,0b0010,0b0100,0b1000,0b1000};
    case '>': return {0b1000,0b0100,0b0010,0b0001,0b0010,0b0100,0b1000};
    case '<': return {0b0001,0b0010,0b0100,0b1000,0b0100,0b0010,0b0001};
    case '?': return {0b1110,0b0001,0b0001,0b0110,0b0100,0b0000,0b0100};
    case '!': return {0b0110,0b0110,0b0110,0b0110,0b0110,0b0000,0b0110};
    case '+': return {0b0000,0b0010,0b0010,0b1111,0b0010,0b0010,0b0000};
    case '_': return {0b0000,0b0000,0b0000,0b0000,0b0000,0b0000,0b1111};
    case ' ': return {0,0,0,0,0,0,0};
    default:  return {0b1111,0b1001,0b0010,0b0100,0b0010,0b1001,0b1111};
    }
}

void fill(SDL_Renderer* renderer, SDL_Rect rect, SDL_Color colour) {
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderFillRect(renderer, &rect);
}

void outline(SDL_Renderer* renderer, SDL_Rect rect, SDL_Color colour) {
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderDrawRect(renderer, &rect);
}

} // namespace

// Draw crisp, scaled 4x7 bitmap glyphs. No external font library or assets needed.
void draw_text_stub(SDL_Renderer* renderer, int x, int y, const char* text, int scale,
                    SDL_Color colour) {
    if (!text || scale < 1) return;

    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    int cursor = x;
    for (const char* p = text; *p; ++p) {
        const Glyph glyph = glyph_for(*p);
        for (int row = 0; row < 7; ++row) {
            for (int column = 0; column < 4; ++column) {
                const auto mask = static_cast<std::uint8_t>(1u << (3 - column));
                if ((glyph[static_cast<std::size_t>(row)] & mask) != 0) {
                    SDL_Rect pixel{cursor + column * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }
        cursor += 5 * scale;
    }
}

void draw_discover(SDL_Renderer* renderer, int selected_card, const std::array<int, 3>& feedback) {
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
        const char* status[] = {"NOT RATED", "INTERESTED", "MAYBE", "PLAYED", "ENJOYED", "DISLIKED"};
        const int state = std::clamp(feedback[static_cast<std::size_t>(i)], 0, 5);
        draw_text_stub(renderer, x + 10, 370, status[state], 1, state == 0 ? yellow : cyan);
        if (i == selected_card) {
            outline(renderer, SDL_Rect{x + 5, 302, 178, 78}, yellow);
        }
    }

    draw_text_stub(renderer, 24, 423, "B: INTERESTED   X: MAYBE   Y: PLAYED   A: DISLIKE", 1, cyan);
    draw_text_stub(renderer, 24, 438, "L/R: TABS   SELECT: QUIT   FEEDBACK SAVED LOCALLY", 1, muted);
}

void draw_my_taste(SDL_Renderer* renderer, int selected_taste, const std::array<int, 5>& values) {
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

    const SDL_Color colours[] = {cyan, magenta, purple, green, yellow};
    const int starts[] = {142, 187, 232, 277, 322};
    for (int i = 0; i < 5; ++i) {
        draw_text_stub(renderer, 580, starts[i], (std::to_string(values[static_cast<std::size_t>(i)]) + "%").c_str(), 1, colours[i]);
        SDL_Rect track{220, starts[i] - 3, 330, 16};
        fill(renderer, track, SDL_Color{35, 35, 55, 255});
        fill(renderer, SDL_Rect{220, starts[i] - 3, values[static_cast<std::size_t>(i)] * 3, 16}, colours[i]);
        outline(renderer, track, i == selected_taste ? yellow : SDL_Color{85, 90, 120, 255});
    }
    draw_text_stub(renderer, 24, 388, "LEFT/RIGHT ADJUSTS THE SELECTED WEIGHT", 1,
                   SDL_Color{145, 150, 175, 255});
    draw_text_stub(renderer, 24, 414, "B RESETS SELECTED WEIGHT TO 50%", 1, cyan);
}

} // namespace discovery_station::ui
