#pragma once
#include "discovery_station/game.hpp"
#include "discovery_station/recommendation.hpp"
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
    void handle_direction(int dx,int dy);
    void switch_tab();
    void switch_discover_view();
    void handle_confirm();
    void handle_back();
    void apply_feedback(int value);
    void rebuild_recommendations();
    void load_local_library();
    void refresh_visible_media();
    void save_profile();
    void load_profile();
    void render();
    std::size_t browse_first_visible() const;
    std::size_t recommendation_first_visible() const;

    SDL_Window* window_{nullptr};
    SDL_Renderer* renderer_{nullptr};
    SDL_GameController* controller_{nullptr};
    SDL_Joystick* joystick_{nullptr};
    SDL_JoystickID joystick_instance_id_{-1};
    bool running_{false};

    int selected_tab_{0};              // 0 Discover, 1 My Taste
    int discover_view_{0};             // 0 For You, 1 Browse A-Z
    bool browse_expanded_{false};      // Horizontal carousel inside Browse A-Z
    std::size_t selected_recommendation_{0};
    std::size_t selected_browse_{0};
    int selected_taste_{0};

    std::array<int,5> taste_weights_{{78,64,52,82,70}};
    Uint32 last_axis_move_ms_{0};
    Uint32 last_trigger_feedback_ms_{0};

    std::vector<LocalGame> games_;
    std::vector<std::size_t> browse_indices_;
    std::vector<Recommendation> recommendations_;
    std::string roms_root_{"/userdata/roms"};
    std::string library_diagnostic_{"SCANNING LOCAL KNULLI GAMELISTS"};
    std::map<std::string,int> feedback_;

    std::array<SDL_Texture*,3> visible_images_{{nullptr,nullptr,nullptr}};
    std::array<std::string,3> visible_image_paths_;
};
} // namespace discovery_station
