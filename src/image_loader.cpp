#define STB_IMAGE_IMPLEMENTATION
#define STBI_FAILURE_USERMSG
#include "stb_image.h"
#include "discovery_station/image_loader.hpp"
#include <cstdio>
#include <cstring>

namespace discovery_station {
SDL_Texture* load_image_texture(SDL_Renderer* renderer, const std::string& path) {
    if (!renderer || path.empty()) return nullptr;
    int w=0, h=0, channels=0;
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &channels, 4);
    if (!data) {
        std::fprintf(stderr, "Discovery Station: cannot load image %s: %s\n",
                     path.c_str(), stbi_failure_reason() ? stbi_failure_reason() : "unknown");
        return nullptr;
    }
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096) {
        stbi_image_free(data);
        return nullptr;
    }
    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGBA32);
    if (!surface) { stbi_image_free(data); return nullptr; }
    auto* dst = static_cast<unsigned char*>(surface->pixels);
    for (int y=0; y<h; ++y) {
        std::memcpy(dst + static_cast<std::size_t>(y) * surface->pitch,
                    data + static_cast<std::size_t>(y) * w * 4,
                    static_cast<std::size_t>(w) * 4);
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    stbi_image_free(data);
    if (texture) SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    return texture;
}
} // namespace discovery_station
