#pragma once
#include "discovery_station/game.hpp"
#include <string>
#include <vector>
namespace discovery_station {
std::vector<LocalGame> load_local_games(std::string& roms_root, std::string& diagnostic);
}
