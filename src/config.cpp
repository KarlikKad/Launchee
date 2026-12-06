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
    fs::path p = configFilePath();
    std::error_code ec;
    const bool exists = fs::exists(p, ec);
    if (ec) {
        error = "config error in " + p.string() + ": cannot check file: " + ec.message();
        return false;
    }
    if (!exists) {
        // Start with an empty launcher. Apps are added through the UI.
        std::vector<App> empty;
        if (!saveApps(empty, error)) return false;
        apps.clear();
        return true;
    }
    try {
        std::ifstream f(p);
        if (!f) {
            error = "config error in " + p.string() + ": cannot open file";
            return false;
        }
        json j = json::parse(f);
        if (!j.is_object() || !j.contains("apps") || !j["apps"].is_array()) {
            error = "config error in " + p.string() + ": expected an object containing an 'apps' array";
            return false;
        }

        std::vector<App> loaded;
        size_t index = 0;
        for (const auto& item : j["apps"]) {
            const std::string prefix = "config error in " + p.string() +
                                       ": apps[" + std::to_string(index) + "] ";
            if (!item.is_object() ||
                !item.contains("name") || !item["name"].is_string() ||
                !item.contains("target") || !item["target"].is_string()) {
                error = prefix + "must be an object with string 'name' and 'target' fields";
                return false;
            }
            App a;
            a.name = item.at("name").get<std::string>();
            a.target = item.at("target").get<std::string>();
            if (a.name.empty() || a.target.empty()) {
                error = prefix + "'name' and 'target' must not be empty";
                return false;
            }

            std::string t = item.value("type", "binary");
            if (!parseType(t, a.type)) {
                error = prefix + "has unknown app type '" + t + "'";
                return false;
            }
            if (item.contains("args")) {
                if (!item["args"].is_array()) {
                    error = prefix + "'args' must be an array of strings";
                    return false;
                }
                for (const auto& arg : item["args"]) {
                    if (!arg.is_string()) {
                        error = prefix + "'args' must contain only strings";
                        return false;
                    }
                    a.args.push_back(arg.get<std::string>());
                }
            }
            if (item.contains("icon")) {
                if (!item["icon"].is_string()) {
                    error = prefix + "'icon' must be a string";
                    return false;
                }
                a.icon = item["icon"].get<std::string>();
            }
            loaded.push_back(std::move(a));
            ++index;
        }
        apps.swap(loaded);
        return true;
    } catch (const std::exception& e) {
        error = "config error in " + p.string() + ": " + e.what();
        return false;
    }
}
