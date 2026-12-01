#include "discovery_station/app.hpp"
#include "discovery_station/ui.hpp"

#include <cstdio>

namespace discovery_station {

App::~App() {
    shutdown();
}

bool App::initialise() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS) != 0) {
        std::fprintf(stderr, "SDL initialisation failed: %s\n", SDL_GetError());
        return false;
    }

    window_ = SDL_CreateWindow(
        "Discovery Station",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        ui::kLogicalWidth,
        ui::kLogicalHeight,
        SDL_WINDOW_SHOWN
    );
    if (!window_) {
        std::fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        shutdown();
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer_) {
        renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!renderer_) {
        std::fprintf(stderr, "Renderer creation failed: %s\n", SDL_GetError());
        shutdown();
        return false;
    }

    SDL_RenderSetLogicalSize(renderer_, ui::kLogicalWidth, ui::kLogicalHeight);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    running_ = true;
    return true;
}

void App::run() {
    while (running_) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            handle_event(event);
        }
        render();
        SDL_Delay(16);
    }
}

void App::handle_event(const SDL_Event& event) {
    if (event.type == SDL_QUIT) {
        running_ = false;
        return;
    }

    if (event.type == SDL_KEYDOWN && !event.key.repeat) {
        switch (event.key.keysym.sym) {
        case SDLK_ESCAPE:
        case SDLK_q:
            running_ = false;
            break;
        case SDLK_LEFT:
        case SDLK_RIGHT:
            selected_tab_ = 1 - selected_tab_;
            break;
        default:
            break;
        }
    }

    if (event.type == SDL_CONTROLLERBUTTONDOWN) {
        switch (event.cbutton.button) {
        case SDL_CONTROLLER_BUTTON_BACK:
            running_ = false;
            break;
        case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
        case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
            selected_tab_ = 1 - selected_tab_;
            break;
        default:
            break;
        }
    }
}

void App::render() {
    SDL_SetRenderDrawColor(renderer_, 5, 5, 12, 255);
    SDL_RenderClear(renderer_);

    if (selected_tab_ == 0) {
        ui::draw_discover(renderer_, 0);
    } else {
        ui::draw_my_taste(renderer_);
    }

    SDL_SetRenderDrawColor(renderer_, 20, 20, 35, 255);
    SDL_Rect footer{0, 452, ui::kLogicalWidth, 28};
    SDL_RenderFillRect(renderer_, &footer);
    ui::draw_text_stub(renderer_, 12, 459, "D-PAD: NAVIGATE   L/R: SWITCH   BACK: QUIT", 1,
                       SDL_Color{145, 150, 175, 255});

    SDL_RenderPresent(renderer_);
}

void App::shutdown() {
    if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    SDL_Quit();
}

} // namespace discovery_station
