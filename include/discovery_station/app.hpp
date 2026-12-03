#pragma once

#include <SDL.h>
#include <array>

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
    void save_profile();
    void load_profile();
    void render();

    SDL_Window* window_{nullptr};
    SDL_Renderer* renderer_{nullptr};
    SDL_GameController* controller_{nullptr};
    SDL_Joystick* joystick_{nullptr};
    SDL_JoystickID joystick_instance_id_{-1};
    bool running_{false};
    int selected_tab_{0};
    int selected_card_{0};
    int selected_taste_{0};
    std::array<int, 3> feedback_{{0, 0, 0}};
    std::array<int, 5> taste_weights_{{78, 64, 52, 82, 70}};
    Uint32 last_axis_move_ms_{0};
};

} // namespace discovery_station
