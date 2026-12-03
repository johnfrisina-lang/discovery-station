#pragma once
#include "discovery_station/game.hpp"
#include <array>
#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace discovery_station {
struct Recommendation {
    std::size_t game_index{0};
    int score{0};
    std::string reason;
};
std::vector<Recommendation> build_recommendations(
    const std::vector<LocalGame>& games,
    const std::map<std::string,int>& feedback,
    const std::array<int,5>& manual_weights);
}
