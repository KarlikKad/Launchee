#pragma once
#include <memory>
#include <string>
#include <vector>

#include "launch.hpp"
#include "ui.hpp"

struct InstalledApp {
    std::string name;
    AppType type;                   // Binary (native app), Flatpak or Snap
    std::string target;             // command, Flatpak app id or Snap name
    std::vector<std::string> args;  // arguments from the .desktop Exec line (field codes removed)
    std::string detail{};           // shown instead of the type tag when set (e.g. the folder a command lives in)
    std::string icon{};             // Icon= value of the .desktop file (a name or a path)
};

enum class DesktopSource { Native, Flatpak, Snap };

// Reads one .desktop file. Returns false for entries that are not launchable apps
// (hidden, NoDisplay, terminal-only, not Type=Application, no name/command).
bool parseDesktopFile(const std::string& path, DesktopSource source, InstalledApp& out);

// Every executable file in the directories of $PATH, one entry per command name (the first
// directory in $PATH wins, like a shell). `target` is just the command name.
std::vector<InstalledApp> scanPathExecutables();

// Looks at the .desktop files of native, Flatpak and Snap apps. Runs no external programs.
std::vector<InstalledApp> scanInstalledApps();

// Searchable list of apps or commands. Multi mode: A ticks, Start adds the ticked ones, Y cycles the
// kind filter. Single mode: A picks the highlighted entry, and (allowBrowse) Y asks for a file browser
// instead. X opens a search box on the on-screen keyboard; typing on a physical keyboard searches too.
class InstalledPicker {
public:
    // onlyType: -1 = all kinds, otherwise an AppType value (0 Binary, 2 Flatpak, 3 Snap).
    InstalledPicker(bool multi, std::vector<InstalledApp> items, int onlyType, int keyboardLayout = 0,
                    bool allowBrowse = false);
    void press(Btn b);
    void text(const std::string& s);
    void backspace();
    bool searching() const { return search != nullptr; }  // the on-screen search keyboard is open
    void draw(const Gfx& g) const;

    bool finished = false, accepted = false, browseRequested = false;
    std::vector<InstalledApp> chosen;

private:
    void refilter();
    bool multi;
    bool lockFilter;
    int filter;
    int keyboardLayout;
    bool allowBrowse;
    std::vector<InstalledApp> all;
    std::vector<char> checked;  // parallel to `all`
    std::vector<int> shown;     // indices into `all` that pass the filter and the search
    std::string query;          // lower-case search text
    std::unique_ptr<OnScreenKeyboard> search;
    int sel = 0;
};
