#pragma once

#include <SDL.h>
#include <array>

namespace discovery_station::ui {

constexpr int kLogicalWidth = 640;
constexpr int kLogicalHeight = 480;

void draw_discover(SDL_Renderer* renderer, int selected_card,
                   const std::array<int, 3>& feedback);
void draw_my_taste(SDL_Renderer* renderer, int selected_taste,
                   const std::array<int, 5>& weights);
void draw_text_stub(SDL_Renderer* renderer, int x, int y, const char* text, int scale,
                    SDL_Color colour);

} // namespace discovery_station::ui
