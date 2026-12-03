#include "discovery_station/local_library.hpp"
#include "tinyxml2.h"
#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <filesystem>
#include <string>
#include <system_error>

namespace discovery_station {
namespace fs = std::filesystem;
namespace {
std::string child_text(const tinyxml2::XMLElement* parent, const char* name) {
    if (!parent) return {};
    const auto* node = parent->FirstChildElement(name);
    const char* text = node ? node->GetText() : nullptr;
    return text ? text : "";
}
std::string resolve_path(const fs::path& system_dir, const std::string& value) {
    if (value.empty()) return {};
    fs::path p(value);
    if (value[0] == '~') {
        const char* home = std::getenv("HOME");
        if (home && (value.size() == 1 || value[1] == '/'))
            p = fs::path(home) / (value.size() > 2 ? value.substr(2) : "");
    } else if (p.is_relative()) {
        p = system_dir / p;
    }
    return p.lexically_normal().string();
}
int as_int(const std::string& v) {
    try { return std::stoi(v); } catch (...) { return 0; }
}
float as_float(const std::string& v) {
    try { return std::stof(v); } catch (...) { return 0.0F; }
}
}

std::vector<LocalGame> load_local_games(std::string& roms_root, std::string& diagnostic) {
    std::vector<LocalGame> games;
    if (const char* override_root = std::getenv("DISCOVERY_STATION_ROMS"))
        if (*override_root) roms_root = override_root;
    if (roms_root.empty()) roms_root = "/userdata/roms";

    fs::path root(roms_root);
    std::error_code ec;
    if (!fs::is_directory(root, ec)) {
        ec.clear();
        if (fs::is_directory("/roms", ec)) {
            root = "/roms";
            roms_root = root.string();
        } else {
            diagnostic = "ROM FOLDER NOT FOUND: " + roms_root;
            return games;
        }
    }

    int lists = 0;
    for (fs::directory_iterator it(root, ec), end; it != end && !ec; it.increment(ec)) {
        if (!it->is_directory(ec) || ec) { ec.clear(); continue; }
        const fs::path system_dir = it->path();
        const fs::path list_path = system_dir / "gamelist.xml";
        if (!fs::is_regular_file(list_path, ec) || ec) { ec.clear(); continue; }

        tinyxml2::XMLDocument doc;
        if (doc.LoadFile(list_path.string().c_str()) != tinyxml2::XML_SUCCESS) continue;
        const auto* list = doc.FirstChildElement("gameList");
        if (!list) continue;
        ++lists;
        const std::string system = system_dir.filename().string();

        for (const auto* e = list->FirstChildElement("game"); e; e = e->NextSiblingElement("game")) {
            LocalGame g;
            g.system = system;
            g.name = child_text(e, "name");
            g.game_path = child_text(e, "path");
            if (g.name.empty() || g.game_path.empty()) continue;

            fs::path actual(g.game_path);
            if (actual.is_relative()) actual = system_dir / actual;
            if (!fs::exists(actual.lexically_normal(), ec)) { ec.clear(); continue; }

            g.description = child_text(e, "desc");
            g.image_path = resolve_path(system_dir, child_text(e, "image"));
            g.thumbnail_path = resolve_path(system_dir, child_text(e, "thumbnail"));
            g.video_path = resolve_path(system_dir, child_text(e, "video"));
            g.marquee_path = resolve_path(system_dir, child_text(e, "marquee"));
            g.genre = child_text(e, "genre");
            g.developer = child_text(e, "developer");
            g.publisher = child_text(e, "publisher");
            g.release_date = child_text(e, "releasedate");
            g.play_count = as_int(child_text(e, "playcount"));
            g.rating = as_float(child_text(e, "rating"));
            games.push_back(std::move(g));
        }
    }

    std::sort(games.begin(), games.end(), [](const LocalGame& a, const LocalGame& b) {
        if (a.system != b.system) return a.system < b.system;
        return a.name < b.name;
    });
    diagnostic = std::to_string(games.size()) + " GAMES FROM " + std::to_string(lists) + " GAMELISTS";
    return games;
}
} // namespace discovery_station
