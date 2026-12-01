#pragma once

#include <SDL.h>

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
    void handle_event(const SDL_Event& event);
    void render();

    SDL_Window* window_{nullptr};
    SDL_Renderer* renderer_{nullptr};
    bool running_{false};
    int selected_tab_{0};
};

} // namespace discovery_station
