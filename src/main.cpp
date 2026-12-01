#include "discovery_station/app.hpp"

int main(int, char**) {
    discovery_station::App app;
    if (!app.initialise()) {
        return 1;
    }
    app.run();
    return 0;
}
