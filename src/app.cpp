#include "discovery_station/app.hpp"
#include "discovery_station/ui.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>

namespace discovery_station {
namespace {

constexpr int kAxisDeadZone = 16000;
constexpr Uint32 kAxisRepeatMs = 170;

} // namespace

App::~App() {
    shutdown();
}

bool App::initialise() {
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER |
                 SDL_INIT_JOYSTICK | SDL_INIT_EVENTS) != 0) {
        std::fprintf(stderr, "SDL initialisation failed: %s\n", SDL_GetError());
        return false;
    }

    SDL_GameControllerEventState(SDL_ENABLE);
    SDL_JoystickEventState(SDL_ENABLE);

    window_ = SDL_CreateWindow(
        "Discovery Station",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        ui::kLogicalWidth,
        ui::kLogicalHeight,
        SDL_WINDOW_FULLSCREEN_DESKTOP
    );
    if (!window_) {
        window_ = SDL_CreateWindow(
            "Discovery Station",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            ui::kLogicalWidth,
            ui::kLogicalHeight,
            SDL_WINDOW_SHOWN
        );
    }
    if (!window_) {
        std::fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        shutdown();
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, -1,
                                   SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) {
        renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    }
    if (!renderer_) {
        renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!renderer_) {
        std::fprintf(stderr, "Renderer creation failed: %s\n", SDL_GetError());
        shutdown();
        return false;
    }

    SDL_RenderSetLogicalSize(renderer_, ui::kLogicalWidth, ui::kLogicalHeight);
    SDL_RenderSetIntegerScale(renderer_, SDL_TRUE);

    open_controllers();
    load_profile();
    running_ = true;
    return true;
}

void App::open_controllers() {
    if (controller_ || joystick_) return;

    const int count = SDL_NumJoysticks();
    for (int i = 0; i < count; ++i) {
        if (SDL_IsGameController(i)) {
            controller_ = SDL_GameControllerOpen(i);
            if (controller_) {
                const char* name = SDL_GameControllerName(controller_);
                std::fprintf(stderr, "Discovery Station: opened controller %s\n",
                             name ? name : "(unknown)");
                return;
            }
        }
    }

    // Some KNULLI controller configurations are visible to SDL as raw joysticks
    // but have no SDL_GameController mapping. Read their D-pad/axes directly.
    if (count > 0) {
        joystick_ = SDL_JoystickOpen(0);
        if (joystick_) {
            joystick_instance_id_ = SDL_JoystickInstanceID(joystick_);
            const char* name = SDL_JoystickName(joystick_);
            std::fprintf(stderr, "Discovery Station: opened raw joystick %s\n",
                         name ? name : "(unknown)");
        }
    }
}

void App::run() {
    render();
    while (running_) {
        SDL_Event event;
        if (SDL_WaitEventTimeout(&event, 250) != 0) {
            handle_event(event);
            while (SDL_PollEvent(&event)) {
                handle_event(event);
            }
        }
        if (running_) render();
    }
}

void App::switch_tab() {
    selected_tab_ = 1 - selected_tab_;
}

void App::handle_direction(int dx, int dy) {
    if (selected_tab_ == 0) {
        if (dx != 0) {
            selected_card_ = std::clamp(selected_card_ + dx, 0, 2);
        }
        if (dy < 0) switch_tab();
    } else {
        if (dy != 0) {
            selected_taste_ = std::clamp(selected_taste_ + dy, 0, 4);
        }
        if (dx != 0) {
            taste_weights_[static_cast<std::size_t>(selected_taste_)] =
                std::clamp(taste_weights_[static_cast<std::size_t>(selected_taste_)] +
                               dx * 5, 0, 100);
            save_profile();
        }
    }
}

void App::apply_feedback(int value) {
    if (selected_tab_ != 0) return;
    feedback_[static_cast<std::size_t>(selected_card_)] = value;
    save_profile();
}

void App::activate() {
    if (selected_tab_ == 0) {
        apply_feedback(1); // Interested
    } else {
        taste_weights_[static_cast<std::size_t>(selected_taste_)] = 50;
        save_profile();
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
        case SDLK_LEFT:  handle_direction(-1, 0); break;
        case SDLK_RIGHT: handle_direction(1, 0); break;
        case SDLK_UP:    handle_direction(0, -1); break;
        case SDLK_DOWN:  handle_direction(0, 1); break;
        case SDLK_TAB:   switch_tab(); break;
        case SDLK_RETURN:
        case SDLK_SPACE: activate(); break;
        case SDLK_m: apply_feedback(2); break; // Maybe
        case SDLK_p: apply_feedback(3); break; // Played
        case SDLK_e: apply_feedback(4); break; // Enjoyed
        case SDLK_d: apply_feedback(5); break; // Disliked
        default: break;
        }
        return;
    }

    if (event.type == SDL_CONTROLLERDEVICEADDED) {
        open_controllers();
        return;
    }

    if (event.type == SDL_CONTROLLERDEVICEREMOVED) {
        if (controller_ &&
            SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller_)) ==
                event.cdevice.which) {
            SDL_GameControllerClose(controller_);
            controller_ = nullptr;
        }
        open_controllers();
        return;
    }

    if (event.type == SDL_JOYDEVICEADDED) {
        open_controllers();
        return;
    }

    if (event.type == SDL_JOYDEVICEREMOVED) {
        if (joystick_ && joystick_instance_id_ == event.jdevice.which) {
            SDL_JoystickClose(joystick_);
            joystick_ = nullptr;
            joystick_instance_id_ = -1;
        }
        open_controllers();
        return;
    }

    if (event.type == SDL_CONTROLLERBUTTONDOWN) {
        switch (event.cbutton.button) {
        case SDL_CONTROLLER_BUTTON_DPAD_UP:    handle_direction(0, -1); break;
        case SDL_CONTROLLER_BUTTON_DPAD_DOWN:  handle_direction(0, 1); break;
        case SDL_CONTROLLER_BUTTON_DPAD_LEFT:  handle_direction(-1, 0); break;
        case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: handle_direction(1, 0); break;
        // Retain the same confirm/back convention as the existing KNULLI app:
        // SDL B selects; SDL A returns from the secondary screen to Discover.
        case SDL_CONTROLLER_BUTTON_B: activate(); break;
        case SDL_CONTROLLER_BUTTON_A:
            if (selected_tab_ == 1) selected_tab_ = 0;
            else apply_feedback(5);
            break;
        case SDL_CONTROLLER_BUTTON_X: apply_feedback(2); break;
        case SDL_CONTROLLER_BUTTON_Y: apply_feedback(3); break;
        case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
            selected_tab_ = 0;
            break;
        case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
            selected_tab_ = 1;
            break;
        case SDL_CONTROLLER_BUTTON_START: switch_tab(); break;
        case SDL_CONTROLLER_BUTTON_BACK: running_ = false; break;
        default: break;
        }
        return;
    }

    if (event.type == SDL_CONTROLLERAXISMOTION) {
        const Uint32 now = SDL_GetTicks();
        if (now - last_axis_move_ms_ >= kAxisRepeatMs) {
            if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTX) {
                if (event.caxis.value <= -kAxisDeadZone) {
                    handle_direction(-1, 0);
                    last_axis_move_ms_ = now;
                } else if (event.caxis.value >= kAxisDeadZone) {
                    handle_direction(1, 0);
                    last_axis_move_ms_ = now;
                }
            } else if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTY) {
                if (event.caxis.value <= -kAxisDeadZone) {
                    handle_direction(0, -1);
                    last_axis_move_ms_ = now;
                } else if (event.caxis.value >= kAxisDeadZone) {
                    handle_direction(0, 1);
                    last_axis_move_ms_ = now;
                }
            }
        }
        return;
    }

    if (event.type == SDL_JOYHATMOTION &&
        (!controller_ && joystick_ && event.jhat.which == joystick_instance_id_)) {
        if (event.jhat.value & SDL_HAT_UP) handle_direction(0, -1);
        else if (event.jhat.value & SDL_HAT_DOWN) handle_direction(0, 1);
        else if (event.jhat.value & SDL_HAT_LEFT) handle_direction(-1, 0);
        else if (event.jhat.value & SDL_HAT_RIGHT) handle_direction(1, 0);
        return;
    }

    if (event.type == SDL_JOYAXISMOTION &&
        (!controller_ && joystick_ && event.jaxis.which == joystick_instance_id_)) {
        const Uint32 now = SDL_GetTicks();
        if (now - last_axis_move_ms_ >= kAxisRepeatMs) {
            if (event.jaxis.axis == 0 && event.jaxis.value <= -kAxisDeadZone) {
                handle_direction(-1, 0);
                last_axis_move_ms_ = now;
            } else if (event.jaxis.axis == 0 && event.jaxis.value >= kAxisDeadZone) {
                handle_direction(1, 0);
                last_axis_move_ms_ = now;
            } else if (event.jaxis.axis == 1 && event.jaxis.value <= -kAxisDeadZone) {
                handle_direction(0, -1);
                last_axis_move_ms_ = now;
            } else if (event.jaxis.axis == 1 && event.jaxis.value >= kAxisDeadZone) {
                handle_direction(0, 1);
                last_axis_move_ms_ = now;
            }
        }
        return;
    }

    if (event.type == SDL_JOYBUTTONDOWN &&
        (!controller_ && joystick_ && event.jbutton.which == joystick_instance_id_)) {
        // Basic raw-joystick fallback for devices without an SDL mapping.
        // Standard face-button order: south, east, west, north.
        switch (event.jbutton.button) {
        case 0: activate(); break;
        case 1:
            if (selected_tab_ == 1) selected_tab_ = 0;
            else apply_feedback(5);
            break;
        case 2: apply_feedback(2); break;
        case 3: apply_feedback(3); break;
        case 6: switch_tab(); break;
        case 7: running_ = false; break;
        default: break;
        }
    }
}

void App::load_profile() {
    char* base_path = SDL_GetPrefPath("OpenAI", "DiscoveryStation");
    if (!base_path) return;
    const std::string path = std::string(base_path) + "profile.ini";
    SDL_free(base_path);

    std::ifstream input(path);
    if (!input) return;

    std::string line;
    while (std::getline(input, line)) {
        std::istringstream row(line);
        std::string key;
        if (!std::getline(row, key, '=')) continue;
        std::string values;
        if (!std::getline(row, values)) continue;
        std::istringstream list(values);
        if (key == "feedback") {
            for (int& value : feedback_) {
                std::string token;
                if (!std::getline(list, token, ',')) break;
                try { value = std::clamp(std::stoi(token), 0, 5); } catch (...) {}
            }
        } else if (key == "taste") {
            for (int& value : taste_weights_) {
                std::string token;
                if (!std::getline(list, token, ',')) break;
                try { value = std::clamp(std::stoi(token), 0, 100); } catch (...) {}
            }
        }
    }
}

void App::save_profile() {
    char* base_path = SDL_GetPrefPath("OpenAI", "DiscoveryStation");
    if (!base_path) return;
    const std::string path = std::string(base_path) + "profile.ini";
    SDL_free(base_path);

    std::ofstream output(path, std::ios::trunc);
    if (!output) return;
    output << "feedback=" << feedback_[0] << "," << feedback_[1] << "," << feedback_[2] << "\n";
    output << "taste=" << taste_weights_[0] << "," << taste_weights_[1] << ","
           << taste_weights_[2] << "," << taste_weights_[3] << ","
           << taste_weights_[4] << "\n";
}

void App::render() {
    SDL_SetRenderDrawColor(renderer_, 5, 5, 12, 255);
    SDL_RenderClear(renderer_);

    if (selected_tab_ == 0) {
        ui::draw_discover(renderer_, selected_card_, feedback_);
    } else {
        ui::draw_my_taste(renderer_, selected_taste_, taste_weights_);
    }

    SDL_SetRenderDrawColor(renderer_, 20, 20, 35, 255);
    SDL_Rect footer{0, 452, ui::kLogicalWidth, 28};
    SDL_RenderFillRect(renderer_, &footer);
    if (selected_tab_ == 0) {
        ui::draw_text_stub(renderer_, 8, 459,
            "D-PAD CARDS  B LIKE  X MAYBE  Y PLAYED  A DISLIKE  START TABS  SELECT QUIT",
            1, SDL_Color{145, 220, 240, 255});
    } else {
        ui::draw_text_stub(renderer_, 8, 459,
            "UP/DOWN WEIGHT  LEFT/RIGHT ADJUST  B RESET  START TABS  A DISCOVER",
            1, SDL_Color{145, 220, 240, 255});
    }
    SDL_RenderPresent(renderer_);
}

void App::shutdown() {
    save_profile();
    if (controller_) {
        SDL_GameControllerClose(controller_);
        controller_ = nullptr;
    }
    if (joystick_) {
        SDL_JoystickClose(joystick_);
        joystick_ = nullptr;
    }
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
