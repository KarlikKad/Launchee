#include "theme_loader.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <fstream>
#include <exception>
#include <system_error>

namespace {
SDL_Color foregroundFor(SDL_Color tile) {
    const int luminance = (299 * tile.r + 587 * tile.g + 114 * tile.b) / 1000;
    return luminance >= 150 ? SDL_Color{28, 32, 43, 255}
                            : SDL_Color{245, 245, 248, 255};
}

SDL_Color mutedFor(SDL_Color foreground) {
    return foreground.r < 128 ? SDL_Color{82, 88, 102, 255}
                              : SDL_Color{190, 194, 207, 255};
}
}

std::vector<Theme> loadThemes(
    const std::filesystem::path& folder,
    const std::function<void(const std::filesystem::path&, const std::string&)>& onSkipped) {
    std::vector<Theme> result;
    std::error_code ec;
    std::filesystem::create_directories(folder, ec);
    if (ec) {
        if (onSkipped) onSkipped(folder, "cannot create theme directory: " + ec.message());
        return result;
    }

    std::filesystem::directory_iterator item(folder, ec), end;
    if (ec) {
        if (onSkipped) onSkipped(folder, "cannot read theme directory: " + ec.message());
        return result;
    }
    for (; item != end; item.increment(ec)) {
        if (ec) {
            if (onSkipped) onSkipped(folder, "error reading theme directory: " + ec.message());
            break;
        }
        std::error_code statusError;
        if (!item->is_regular_file(statusError) || item->path().extension() != ".json") continue;
        std::ifstream in(item->path());
        if (!in) {
            if (onSkipped) onSkipped(item->path(), "cannot open file");
            continue;
        }
        try {
            nlohmann::json j;
            in >> j;
            auto rgb = [](const nlohmann::json& v) {
                auto clamp=[](int x){ return (Uint8)std::max(0, std::min(255, x)); };
                return SDL_Color{clamp(v.at(0).get<int>()), clamp(v.at(1).get<int>()),
                                  clamp(v.at(2).get<int>()), 255};
            };
            const SDL_Color background = rgb(j.at("background"));
            const SDL_Color tile = rgb(j.at("tile"));
            const SDL_Color foreground = foregroundFor(tile);
            result.push_back(Theme{j.value("name", item->path().stem().string()),
                                   background, tile, rgb(j.at("accent")),
                                   foreground, mutedFor(foreground)});
        } catch (const std::exception& e) {
            if (onSkipped) onSkipped(item->path(), e.what());
        }
    }
    std::sort(result.begin(), result.end(), [](const Theme& a, const Theme& b) {
        const bool aDefault = a.name == "LivingDeck Light";
        const bool bDefault = b.name == "LivingDeck Light";
        if (aDefault != bDefault) return !aDefault;
        return a.name < b.name;
    });
    return result;
}
