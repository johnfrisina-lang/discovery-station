#pragma once
#include "discovery_station/game.hpp"
#include "discovery_station/recommendation.hpp"
#include <SDL.h>
#include <array>
#include <map>
#include <vector>

namespace discovery_station::ui {
constexpr int kLogicalWidth=640;
constexpr int kLogicalHeight=480;

void draw_recommendations(SDL_Renderer* renderer,
    const std::vector<LocalGame>& games,
    const std::vector<Recommendation>& recommendations,
    std::size_t selected,
    const std::array<SDL_Texture*,3>& images,
    const std::map<std::string,int>& feedback);

void draw_browse_list(SDL_Renderer* renderer,
    const std::vector<LocalGame>& games,
    const std::vector<std::size_t>& browse_indices,
    std::size_t selected,
    std::size_t first_visible,
    SDL_Texture* selected_image);

void draw_browse_expanded(SDL_Renderer* renderer,
    const std::vector<LocalGame>& games,
    const std::vector<std::size_t>& browse_indices,
    std::size_t selected,
    const std::array<SDL_Texture*,3>& images,
    const std::map<std::string,int>& feedback);

void draw_my_taste(SDL_Renderer* renderer,int selected_taste,
                   const std::array<int,5>& weights);
void draw_text_stub(SDL_Renderer* renderer,int x,int y,const char* text,int scale,
                    SDL_Color colour);
} // namespace discovery_station::ui
