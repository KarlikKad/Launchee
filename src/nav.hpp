#pragma once
#include <string>

enum class Dir { Left, Right, Up, Down };

// Grid that fills left to right, then wraps to the next row (scrolls down).
inline void moveSel(int& sel, int count, int cols, Dir d) {
    int n = sel;
    switch (d) {
        case Dir::Left:  if (sel % cols > 0) n = sel - 1; break;
        case Dir::Right: if (sel % cols < cols - 1 && sel + 1 < count) n = sel + 1; break;
        case Dir::Up:    if (sel - cols >= 0) n = sel - cols; break;
        case Dir::Down:
            if (sel + cols < count) n = sel + cols;
            else if (sel / cols < (count - 1) / cols) n = count - 1;  // short last row
            break;
    }
    sel = n;
}

// Two rows filled column by column, scrolling sideways: item 0 is top-left, item 1 is below it,
// item 2 is the top of the next column, and so on.
inline void moveSelRows(int& sel, int count, Dir d) {
    int n = sel;
    switch (d) {
        case Dir::Left:  if (sel >= 2) n = sel - 2; break;
        case Dir::Right:
            if (sel + 2 < count) n = sel + 2;
            else if (sel % 2 == 1 && sel + 1 < count) n = sel + 1;  // the last column only has its top tile
            break;
        case Dir::Up:    if (sel % 2 == 1) n = sel - 1; break;
        case Dir::Down:  if (sel % 2 == 0 && sel + 1 < count) n = sel + 1; break;
    }
    sel = n;
}
