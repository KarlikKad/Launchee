#include "theme_loader.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <unistd.h>

namespace fs = std::filesystem;

int main() {
    const fs::path dir = fs::temp_directory_path() /
        ("livingdeck-themes-" + std::to_string(static_cast<long long>(getpid())));
    fs::create_directories(dir);
    {
        std::ofstream good(dir / "good.json");
        good << R"({"name":"Good","background":[1,2,3],"tile":[250,250,250],"accent":[4,5,6]})";
        std::ofstream malformed(dir / "malformed.json");
        malformed << R"({"name":)";
        std::ofstream incomplete(dir / "incomplete.json");
        incomplete << R"({"background":[1,2,3]})";
    }

    int skipped = 0;
    std::string diagnostic;
    auto themes = loadThemes(dir, [&](const fs::path& file, const std::string& reason) {
        ++skipped;
        diagnostic += file.filename().string() + ": " + reason + "\n";
    });
    fs::remove_all(dir);
    if (themes.size() != 1 || themes.front().name != "Good")
        throw std::runtime_error("valid theme should load while invalid themes are skipped");
    if (skipped != 2 || diagnostic.find("malformed.json") == std::string::npos ||
        diagnostic.find("incomplete.json") == std::string::npos)
        throw std::runtime_error("each malformed theme should have a useful diagnostic");
}
