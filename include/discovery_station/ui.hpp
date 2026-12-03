#pragma once
#include "discovery_station/game.hpp"
#include <SDL.h>
#include <array>
#include <map>
#include <vector>
namespace discovery_station::ui {
constexpr int kLogicalWidth = 640;
constexpr int kLogicalHeight = 480;
void draw_discover(SDL_Renderer* renderer, const std::vector<LocalGame>& games,
                   std::size_t selected_game, std::size_t first_visible,
                   const std::array<SDL_Texture*,3>& screenshots,
                   const std::array<SDL_Texture*,3>& thumbnails,
                   const std::map<std::string,int>& feedback);
void draw_my_taste(SDL_Renderer* renderer, int selected_taste,
                   const std::array<int,5>& weights);
void draw_text_stub(SDL_Renderer* renderer, int x, int y, const char* text, int scale,
                    SDL_Color colour);
} // namespace discovery_station::ui
