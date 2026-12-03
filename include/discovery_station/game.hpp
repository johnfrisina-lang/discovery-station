#pragma once
#include <string>

namespace discovery_station {
struct LocalGame {
    std::string system, name, game_path, description;
    std::string image_path, thumbnail_path, video_path, marquee_path;
    std::string genre, developer, publisher, release_date;
    int play_count{0};
    float rating{0.0F};
};
inline std::string local_game_key(const LocalGame& game) {
    return game.system + "|" + game.game_path;
}
} // namespace discovery_station
