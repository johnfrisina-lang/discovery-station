#pragma once
#include "discovery_station/game.hpp"
#include <SDL.h>
#include <array>
#include <map>
#include <string>
#include <vector>

namespace discovery_station {
class App {
public:
    App() = default;
    ~App();
    App(const App&) = delete;
    App& operator=(const App&) = delete;
    bool initialise();
    void run();

private:
    void shutdown();
    void open_controllers();
    void handle_event(const SDL_Event& event);
    void handle_direction(int dx, int dy);
    void switch_tab();
    void apply_feedback(int value);
    void activate();
    void load_local_library();
    void refresh_visible_media();
    void save_profile();
    void load_profile();
    std::size_t first_visible_game() const;
    void render();

    SDL_Window* window_{nullptr};
    SDL_Renderer* renderer_{nullptr};
    SDL_GameController* controller_{nullptr};
    SDL_Joystick* joystick_{nullptr};
    SDL_JoystickID joystick_instance_id_{-1};
    bool running_{false};
    int selected_tab_{0};
    std::size_t selected_game_{0};
    int selected_taste_{0};
    std::array<int, 5> taste_weights_{{78,64,52,82,70}};
    Uint32 last_axis_move_ms_{0};

    std::vector<LocalGame> games_;
    std::string roms_root_{"/userdata/roms"};
    std::string library_diagnostic_{"SCANNING KNULLI GAMELISTS"};
    std::map<std::string,int> feedback_;
    std::array<SDL_Texture*,3> screenshot_textures_{{nullptr,nullptr,nullptr}};
    std::array<SDL_Texture*,3> thumbnail_textures_{{nullptr,nullptr,nullptr}};
    std::array<std::string,3> screenshot_cache_paths_;
    std::array<std::string,3> thumbnail_cache_paths_;
};
} // namespace discovery_station
