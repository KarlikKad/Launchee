#pragma once
#include <string>
#include <vector>

#include "launch.hpp"

// ~/.config/livingdeck/apps.json (or $XDG_CONFIG_HOME/livingdeck/apps.json)
std::string configFilePath();

// Loads the app list. A missing file is created as an empty list.
// Invalid JSON or invalid app fields return false and leave `apps` unchanged;
// the config file is never overwritten on a load error.
bool loadApps(std::vector<App>& apps, std::string& error);

// Writes the list atomically (temp file + rename). Used by the settings screen in a later step.
bool saveApps(const std::vector<App>& apps, std::string& error);
