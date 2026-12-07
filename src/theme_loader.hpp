#pragma once

#include "screens.hpp"

#include <filesystem>
#include <functional>
#include <vector>

std::vector<Theme> loadThemes(
    const std::filesystem::path& folder,
    const std::function<void(const std::filesystem::path&, const std::string&)>& onSkipped = {});
