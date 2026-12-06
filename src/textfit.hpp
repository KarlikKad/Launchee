#pragma once
#include <SDL.h>
#include <SDL_ttf.h>

#include <string>
#include <vector>

struct LabelLine {
    SDL_Texture* fill = nullptr;     // the text
    SDL_Texture* outline = nullptr;  // the same text as a dark outline: keeps it readable on any background
    int w = 0, h = 0;                // size of `fill`
    int ow = 0, oh = 0;              // size of `outline`
};

struct TileLabel {
    std::vector<LabelLine> lines;
    int lineSkip = 0;  // vertical distance between lines
    int height = 0;    // all lines together
    int pad = 0;       // how far the outline reaches around the text
};

// Splits `text` into at most maxLines lines that each fit in maxWidth pixels: words are wrapped, a word
// longer than a line is cut, and whatever still does not fit ends in "...". Text is never scaled, so it
// stays sharp.
std::vector<std::string> fitLines(TTF_Font* font, const std::string& text, int maxWidth, int maxLines);

// Width of `text` in pixels.
int textWidth(TTF_Font* font, const std::string& text);
// Shortens to fit maxWidth with "..." at the end ("Long app na...") or at the start ("...ome/user/file").
std::string ellipsizeEnd(TTF_Font* font, const std::string& text, int maxWidth);
std::string ellipsizeStart(TTF_Font* font, const std::string& text, int maxWidth);
// For hint lines such as "A choose    B back": the parts (separated by two or more spaces) are packed onto
// lines of at most maxWidth pixels, so a hint never runs past the edge of its panel or screen.
std::vector<std::string> fitSegments(TTF_Font* font, const std::string& text, int maxWidth, int maxLines);

TileLabel makeTileLabel(SDL_Renderer* ren, TTF_Font* font, const std::string& text, int maxWidth);
void freeTileLabel(TileLabel& label);
