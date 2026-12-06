#pragma once
#include <string>
#include <vector>

#include "launch.hpp"

// ~/.config/livingdeck/apps.json (or $XDG_CONFIG_HOME/livingdeck/apps.json)
std::string configFilePath();

// Loads the app list. On first run the file is created with sample entries.
// If the file exists but is broken, returns false, fills `error`, and leaves `apps` with the
// sample entries (the broken file is NOT overwritten).
bool loadApps(std::vector<App>& apps, std::string& error);

// Writes the list atomically (temp file + rename). Used by the settings screen in a later step.
bool saveApps(const std::vector<App>& apps, std::string& error);
