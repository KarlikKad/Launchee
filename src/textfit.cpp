#include "textfit.hpp"

#include <algorithm>

std::vector<std::string> fitLines(TTF_Font* font, const std::string& text, int maxWidth, int maxLines);

namespace {

int widthOf(TTF_Font* f, const std::string& s) {
    int w = 0, h = 0;
    TTF_SizeUTF8(f, s.c_str(), &w, &h);
    return w;
}

size_t nextChar(const std::string& s, size_t i) {
    size_t j = i + 1;
    while (j < s.size() && (s[j] & 0xC0) == 0x80) ++j;
    return j;
}

// Longest prefix (whole UTF-8 characters, at least one) that fits in maxWidth.
size_t fittingPrefix(TTF_Font* f, const std::string& w, int maxWidth) {
    size_t cut = 0;
    for (size_t j = nextChar(w, 0);; j = nextChar(w, j)) {
        if (cut > 0 && widthOf(f, w.substr(0, j)) > maxWidth) break;
        cut = j;
        if (j >= w.size()) break;
    }
    return cut;
}

std::string ellipsize(TTF_Font* f, std::string s, int maxWidth) {
    auto dropLast = [&s]() {
        while (!s.empty() && (s.back() & 0xC0) == 0x80) s.pop_back();  // continuation bytes
        if (!s.empty()) s.pop_back();                                    // and the lead byte
    };
    while (!s.empty() && widthOf(f, s + "...") > maxWidth) dropLast();
    while (!s.empty() && s.back() == ' ') s.pop_back();
    return s + "...";
}

SDL_Texture* textTexture(SDL_Renderer* ren, TTF_Font* f, const std::string& s, SDL_Color c, int& w, int& h) {
    SDL_Surface* surf = TTF_RenderUTF8_Blended(f, s.c_str(), c);
    if (!surf) return nullptr;
    SDL_Texture* t = SDL_CreateTextureFromSurface(ren, surf);
    w = surf->w;
    h = surf->h;
    SDL_FreeSurface(surf);
    return t;
}

}  // namespace

int textWidth(TTF_Font* f, const std::string& text) { return f ? widthOf(f, text) : 0; }

std::string ellipsizeEnd(TTF_Font* f, const std::string& text, int maxWidth) {
    if (!f || widthOf(f, text) <= maxWidth) return text;
    return ellipsize(f, text, maxWidth);
}

std::string ellipsizeStart(TTF_Font* f, const std::string& text, int maxWidth) {
    if (!f || widthOf(f, text) <= maxWidth) return text;
    std::string s = text;
    while (!s.empty() && widthOf(f, "..." + s) > maxWidth) {
        size_t cut = nextChar(s, 0);
        s.erase(0, cut);
    }
    return "..." + s;
}

std::vector<std::string> fitSegments(TTF_Font* f, const std::string& text, int maxWidth, int maxLines) {
    if (!f) return {text};
    std::vector<std::string> segs;
    {
        std::string cur;
        for (size_t i = 0; i < text.size(); ++i) {
            if (text[i] == ' ' && i + 1 < text.size() && text[i + 1] == ' ') {  // two or more spaces: a separator
                if (!cur.empty()) segs.push_back(cur);
                cur.clear();
                while (i + 1 < text.size() && text[i + 1] == ' ') ++i;
            } else {
                cur += text[i];
            }
        }
        if (!cur.empty()) segs.push_back(cur);
    }
    const std::string sep = "    ";
    std::vector<std::string> lines;
    std::string line;
    for (const auto& s : segs) {
        const std::string cand = line.empty() ? s : line + sep + s;
        if (widthOf(f, cand) <= maxWidth) { line = cand; continue; }
        if (!line.empty()) { lines.push_back(line); line.clear(); }
        if (widthOf(f, s) <= maxWidth) line = s;
        else for (const auto& piece : fitLines(f, s, maxWidth, 2)) lines.push_back(piece);  // one part wider than a line
    }
    if (!line.empty()) lines.push_back(line);
    if (maxLines > 0 && (int)lines.size() > maxLines) {
        std::string rest;
        for (size_t i = (size_t)maxLines - 1; i < lines.size(); ++i) rest += (rest.empty() ? "" : " ") + lines[i];
        lines.resize((size_t)maxLines - 1);
        lines.push_back(ellipsizeEnd(f, rest, maxWidth));
    }
    return lines;
}

std::vector<std::string> fitLines(TTF_Font* f, const std::string& text, int maxWidth, int maxLines) {
    std::vector<std::string> words;
    {
        std::string cur;
        for (char c : text) {
            if (c == ' ') { if (!cur.empty()) words.push_back(cur); cur.clear(); }
            else cur += c;
        }
        if (!cur.empty()) words.push_back(cur);
    }

    std::vector<std::string> lines;
    std::string cur;
    for (std::string w : words) {
        while (!w.empty()) {
            const std::string cand = cur.empty() ? w : cur + " " + w;
            if (widthOf(f, cand) <= maxWidth) { cur = cand; w.clear(); break; }
            if (!cur.empty()) { lines.push_back(cur); cur.clear(); continue; }  // start a new line
            const size_t cut = fittingPrefix(f, w, maxWidth);                    // a single word that is too wide
            lines.push_back(w.substr(0, cut));
            w = w.substr(cut);
        }
    }
    if (!cur.empty()) lines.push_back(cur);

    if (maxLines > 0 && (int)lines.size() > maxLines) {
        std::string rest;
        for (size_t i = (size_t)maxLines - 1; i < lines.size(); ++i) rest += (rest.empty() ? "" : " ") + lines[i];
        lines.resize((size_t)maxLines - 1);
        lines.push_back(ellipsize(f, rest, maxWidth));
    }
    return lines;
}

TileLabel makeTileLabel(SDL_Renderer* ren, TTF_Font* font, const std::string& text, int maxWidth) {
    TileLabel label;
    if (!font) return label;
    label.pad = 2;
    label.lineSkip = TTF_FontLineSkip(font);
    for (const std::string& line : fitLines(font, text, maxWidth, 2)) {
        LabelLine l;
        l.fill = textTexture(ren, font, line, SDL_Color{255, 255, 255, 255}, l.w, l.h);
        TTF_SetFontOutline(font, label.pad);
        l.outline = textTexture(ren, font, line, SDL_Color{0, 0, 0, 255}, l.ow, l.oh);
        TTF_SetFontOutline(font, 0);
        label.lines.push_back(l);
    }
    label.height = label.lines.empty() ? 0 : label.lineSkip * ((int)label.lines.size() - 1) + label.lines.back().h;
    return label;
}

void freeTileLabel(TileLabel& label) {
    for (auto& l : label.lines) {
        if (l.fill) SDL_DestroyTexture(l.fill);
        if (l.outline) SDL_DestroyTexture(l.outline);
    }
    label.lines.clear();
    label.height = 0;
}
