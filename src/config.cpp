#include "config.hpp"

#include <nlohmann/json.hpp>

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <system_error>

namespace fs = std::filesystem;
using json = nlohmann::json;

namespace {

const char* typeName(AppType t) {
    switch (t) {
        case AppType::Binary:   return "binary";
        case AppType::AppImage: return "appimage";
        case AppType::Flatpak:  return "flatpak";
        case AppType::Snap:     return "snap";
    }
    return "binary";
}

bool parseType(const std::string& s, AppType& t) {
    if (s == "binary")        t = AppType::Binary;
    else if (s == "appimage") t = AppType::AppImage;
    else if (s == "flatpak")  t = AppType::Flatpak;
    else if (s == "snap")     t = AppType::Snap;
    else return false;
    return true;
}

json toJson(const std::vector<App>& apps) {
    json arr = json::array();
    for (const auto& a : apps) {
        json o = {{"name", a.name}, {"type", typeName(a.type)}, {"target", a.target}, {"args", a.args}};
        if (!a.icon.empty()) o["icon"] = a.icon;
        arr.push_back(o);
    }
    return json{{"apps", arr}};
}

}  // namespace

std::string configFilePath() {
    const char* xdg = getenv("XDG_CONFIG_HOME");
    const char* home = getenv("HOME");
    fs::path base = (xdg && *xdg) ? fs::path(xdg) : fs::path(home ? home : ".") / ".config";
    return (base / "livingdeck" / "apps.json").string();
}

bool saveApps(const std::vector<App>& apps, std::string& error) {
    try {
        fs::path p = configFilePath();
        fs::create_directories(p.parent_path());
        fs::path tmp = p;
        tmp += ".tmp";
        {
            std::ofstream f(tmp);
            f << toJson(apps).dump(2) << "\n";
            f.flush();
            if (!f) {
                error = "cannot write " + tmp.string();
                return false;
            }
        }
        fs::rename(tmp, p);
        return true;
    } catch (const std::exception& e) {
        error = std::string("cannot save config: ") + e.what();
        return false;
    }
}

bool loadApps(std::vector<App>& apps, std::string& error) {
    apps.clear();
    fs::path p = configFilePath();
    std::error_code ec;
    if (!fs::exists(p, ec)) {
        // Start with an empty launcher. Apps are added through the UI.
        return saveApps(apps, error);
    }
    try {
        std::ifstream f(p);
        json j = json::parse(f);
        for (const auto& item : j.at("apps")) {
            App a;
            a.name = item.at("name").get<std::string>();
            a.target = item.at("target").get<std::string>();
            std::string t = item.value("type", "binary");
            if (!parseType(t, a.type)) {
                fprintf(stderr, "config: unknown type '%s' for '%s', skipping\n", t.c_str(), a.name.c_str());
                continue;
            }
            a.args = item.value("args", std::vector<std::string>{});
            a.icon = item.value("icon", "");
            apps.push_back(std::move(a));
        }
        return true;
    } catch (const std::exception& e) {
        error = "config error in " + p.string() + ": " + e.what();
        return false;
    }
}
