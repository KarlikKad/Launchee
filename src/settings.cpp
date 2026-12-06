#include "settings.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace {
const char* kLayoutNames[] = {"qwerty", "qwertz", "abcd"};
}

UserSettings loadUserSettings(const fs::path& path) {
    UserSettings s;
    std::ifstream in(path);
    if (!in) return s;
    std::stringstream buf;
    buf << in.rdbuf();
    const std::string text = buf.str();

    try {  // current format: a JSON object
        nlohmann::json j = nlohmann::json::parse(text);
        if (j.is_object()) {
            s.theme = j.value("theme", "");
            if (j.contains("keyboardLayout")) {
                const auto& k = j["keyboardLayout"];
                if (k.is_string()) {
                    const std::string name = k.get<std::string>();
                    for (int i = 0; i < 3; ++i) if (name == kLayoutNames[i]) s.keyboardLayout = i;
                } else if (k.is_number_integer()) {
                    s.keyboardLayout = std::clamp(k.get<int>(), 0, 2);
                }
            }
            s.wallpaper = j.value("wallpaper", "");
            s.wallpaperSlideshow = j.value("wallpaperSlideshow", "");
            s.wallpaperMode = j.value("wallpaperMode", "fill");
            s.wallpaperDim = std::clamp(j.value("wallpaperDim", 40), 0, 80);
            s.showIcons = j.value("showIcons", true);
            s.tileOpacity = std::clamp(j.value("tileOpacity", 100), 30, 100);
            s.tileLayout = j.value("tileLayout", "rows") == "grid" ? "grid" : "rows";
            s.animations = j.value("animations", "normal");
            return s;
        }
    } catch (...) {
    }

    // old format: "<theme index>\n<keyboard layout>\n"
    std::istringstream old(text);
    int t = -1, k = 0;
    if (old >> t) s.legacyThemeIndex = t;
    if (old >> k) s.keyboardLayout = std::clamp(k, 0, 2);
    return s;
}

bool saveUserSettings(const fs::path& path, const UserSettings& s) {
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    fs::path tmp = path;
    tmp += ".tmp";
    {
        std::ofstream out(tmp);
        if (!out) return false;
        nlohmann::json j = nlohmann::json::object();
        j["theme"] = s.theme;
        j["keyboardLayout"] = kLayoutNames[std::clamp(s.keyboardLayout, 0, 2)];
        j["wallpaper"] = s.wallpaper;
        j["wallpaperSlideshow"] = s.wallpaperSlideshow;
        j["wallpaperMode"] = s.wallpaperMode;
        j["wallpaperDim"] = s.wallpaperDim;
        j["showIcons"] = s.showIcons;
        j["tileOpacity"] = s.tileOpacity;
        j["tileLayout"] = s.tileLayout;
        j["animations"] = s.animations;
        out << j.dump(2) << "\n";
        out.flush();
        if (!out) return false;
    }
    fs::rename(tmp, path, ec);
    return !ec;
}
