#pragma once
#include <SDL.h>

#include <algorithm>
#include <string>

struct WallpaperSettings {
    std::string path;  // image file; empty = no wallpaper
    std::string slideshow;  // folder of images; empty = no slideshow
    int mode = 0;      // 0 Fill (crop to cover the screen), 1 Fit (whole image, bars), 2 Stretch
    int dim = 40;      // darkening in percent, 0..80, so tiles and text stay readable
};

// Where to draw an image of texW x texH on a window of winW x winH.
inline SDL_Rect wallpaperRect(int texW, int texH, int winW, int winH, int mode) {
    if (texW <= 0 || texH <= 0 || mode == 2) return SDL_Rect{0, 0, winW, winH};
    const double sx = double(winW) / texW, sy = double(winH) / texH;
    const double s = (mode == 0) ? std::max(sx, sy) : std::min(sx, sy);
    const int dw = (int)(texW * s + 0.5), dh = (int)(texH * s + 0.5);
    return SDL_Rect{(winW - dw) / 2, (winH - dh) / 2, dw, dh};
}

// Names used in settings.json.
inline const char* wallpaperModeName(int mode) { return mode == 1 ? "fit" : mode == 2 ? "stretch" : "fill"; }
inline int wallpaperModeFromName(const std::string& n) { return n == "fit" ? 1 : n == "stretch" ? 2 : 0; }
