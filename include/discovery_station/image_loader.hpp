#pragma once
#include <SDL.h>
#include <string>
namespace discovery_station {
SDL_Texture* load_image_texture(SDL_Renderer* renderer, const std::string& path);
}
