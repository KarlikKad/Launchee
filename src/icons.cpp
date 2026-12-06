#include "icons.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <vector>

namespace fs = std::filesystem;

namespace {

bool isFile(const std::string& p) {
    std::error_code ec;
    return fs::is_regular_file(p, ec);
}

std::string lower(std::string s) {
    for (auto& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

// Looks an icon name up in the icon folders. Results (including misses) are remembered.
std::string lookupName(std::string name) {
    if (name.empty()) return "";
    if (name[0] == '/') return isFile(name) ? name : "";
    for (const char* ext : {".png", ".svg", ".xpm"}) {  // some desktop files include the extension
        const std::string e = ext;
        if (name.size() > e.size() && lower(name.substr(name.size() - e.size())) == e) {
            name.erase(name.size() - e.size());
            break;
        }
    }
    static std::map<std::string, std::string> cache;
    auto hit = cache.find(name);
    if (hit != cache.end()) return hit->second;

    const char* homeEnv = getenv("HOME");
    const std::string home = homeEnv ? homeEnv : "";
    const std::vector<std::string> bases = {
        home + "/.local/share/icons", home + "/.icons", home + "/.local/share/flatpak/exports/share/icons",
        "/var/lib/flatpak/exports/share/icons", "/usr/share/icons", "/usr/local/share/icons"};
    const char* themes[] = {"hicolor", "breeze", "Adwaita", "Papirus", "gnome"};
    const char* sizes[] = {"512x512", "256x256", "192x192", "128x128", "96x96", "72x72", "64x64", "48x48"};

    std::string found;
    // PNG first: SDL_image builds without SVG support cannot load SVG files.
    for (size_t b = 0; b < bases.size() && found.empty(); ++b)
        for (const char* theme : themes)
            for (const char* size : sizes) {
                const std::string p = bases[b] + "/" + theme + "/" + size + "/apps/" + name + ".png";
                if (isFile(p)) { found = p; break; }
                if (!found.empty()) break;
            }
    if (found.empty() && isFile("/usr/share/pixmaps/" + name + ".png")) found = "/usr/share/pixmaps/" + name + ".png";
    for (size_t b = 0; b < bases.size() && found.empty(); ++b)
        for (const char* theme : themes) {
            const std::string p = bases[b] + "/" + theme + "/scalable/apps/" + name + ".svg";
            if (isFile(p)) { found = p; break; }
        }
    if (found.empty() && isFile("/usr/share/pixmaps/" + name + ".svg")) found = "/usr/share/pixmaps/" + name + ".svg";
    if (found.empty() && isFile("/usr/share/pixmaps/" + name + ".xpm")) found = "/usr/share/pixmaps/" + name + ".xpm";
    cache[name] = found;
    return found;
}

}  // namespace

std::string findIconFile(const App& app) {
    std::vector<std::string> names;
    if (!app.icon.empty()) names.push_back(app.icon);

    switch (app.type) {
        case AppType::Flatpak:
            names.push_back(app.target);  // Flatpak icons are named after the app id
            break;
        case AppType::Snap: {
            const std::string snap = app.target.substr(0, app.target.find('.'));
            names.push_back("/snap/" + snap + "/current/meta/gui/icon.png");
            names.push_back(app.target);
            names.push_back(snap);
            break;
        }
        case AppType::AppImage: {
            // "My-App-1.2.3-x86_64.AppImage" -> "my-app": drop version and architecture parts
            const std::string stem = lower(fs::path(app.target).stem().string());
            std::vector<std::string> parts;
            std::string cur;
            for (char c : stem) {
                if (c == '-' || c == '_' || c == ' ') { if (!cur.empty()) parts.push_back(cur); cur.clear(); }
                else cur += c;
            }
            if (!cur.empty()) parts.push_back(cur);
            auto versionish = [](const std::string& t) {
                return std::isdigit((unsigned char)t[0]) || (t.size() > 1 && t[0] == 'v' && std::isdigit((unsigned char)t[1])) ||
                       t == "x86" || t == "x64" || t == "amd64" || t == "linux" || t == "appimage" || t == "stable" || t == "latest";
            };
            while (parts.size() > 1 && versionish(parts.back())) parts.pop_back();
            std::string joined;
            for (const auto& p : parts) joined += (joined.empty() ? "" : "-") + p;
            names.push_back(joined);
            names.push_back(stem);
            if (!parts.empty()) names.push_back(parts[0]);
            break;
        }
        default:
            names.push_back(fs::path(app.target).filename().string());
            break;
    }
    std::string fromName = lower(app.name);
    std::replace(fromName.begin(), fromName.end(), ' ', '-');
    names.push_back(fromName);

    for (const auto& n : names) {
        const std::string p = lookupName(n);
        if (!p.empty()) return p;
    }
    return "";
}
