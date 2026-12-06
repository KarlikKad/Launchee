#pragma once
#include <string>

#include "launch.hpp"

// Finds an image file for an app's icon: the icon saved with the app (a name or a file path), then
// names guessed from the app itself (Flatpak id, Snap name, command, file name). Looks in the
// standard icon folders (hicolor and a few other themes, Flatpak exports, pixmaps), preferring PNG
// in large sizes. Returns "" when nothing is found.
std::string findIconFile(const App& app);
