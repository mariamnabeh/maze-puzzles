#pragma once
#include <random>
#include <algorithm>

struct Pos {
    int r = 0, c = 0;
    bool operator==(const Pos& o) const { return r == o.r && c == o.c; }
    bool operator!=(const Pos& o) const { return !(*this == o); }
};

enum class Dir { Up = 0, Left = 1, Down = 2, Right = 3, None = 4 };
inline constexpr int DR[4] = {-1, 0, 1, 0};
inline constexpr int DC[4] = { 0,-1, 0, 1};
inline int di(Dir d) { return static_cast<int>(d); }

class Maze {
public:
    static constexpr int ROWS = 21;
    static constexpr int COLS = 31;

    void generate(std::mt19937& rng) {
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c) g_[r][c] = '#';
        carve(1, 1, rng);
        braid(rng);
        pellets_ = 0;
    }

    bool inBounds(Pos p) const { return p.r >= 0 && p.r < ROWS && p.c >= 0 && p.c < COLS; }
    bool walkable(Pos p) const { return inBounds(p) && g_[p.r][p.c] != '#'; }
    char at(Pos p)       const { return g_[p.r][p.c]; }
    Pos  playerStart()   const { return {ROWS - 2, COLS / 2}; }
    int  pelletsLeft()   const { return pellets_; }

    int floorCount() const {
        int n = 0;
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c) if (g_[r][c] != '#') ++n;
        return n;
    }

    void fillPellets() {
        pellets_ = 0;
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c)
                if (g_[r][c] != '#') { g_[r][c] = '.'; ++pellets_; }
        Pos s = playerStart();
        g_[s.r][s.c] = ' '; --pellets_;
        const Pos corners[4] = {{1,1},{1,COLS-2},{ROWS-2,1},{ROWS-2,COLS-2}};
        for (const Pos& p : corners) if (g_[p.r][p.c] == '.') g_[p.r][p.c] = 'o';
    }

    char eat(Pos p) {
        char ch = g_[p.r][p.c];
        if (ch == '.' || ch == 'o') { g_[p.r][p.c] = ' '; --pellets_; }
        return ch;
    }

private:
    char g_[ROWS][COLS];
    int  pellets_ = 0;

    void carve(int r, int c, std::mt19937& rng) {
        g_[r][c] = ' ';
        int order[4] = {0, 1, 2, 3};
        std::shuffle(order, order + 4, rng);
        for (int i = 0; i < 4; ++i) {
            int d  = order[i];
            int nr = r + 2 * DR[d], nc = c + 2 * DC[d];
            if (nr < 1 || nr > ROWS - 2 || nc < 1 || nc > COLS - 2) continue;
            if (g_[nr][nc] != '#') continue;
            g_[r + DR[d]][c + DC[d]] = ' ';
            carve(nr, nc, rng);
        }
    }

    void braid(std::mt19937& rng) {
        for (int r = 1; r < ROWS - 1; ++r)
            for (int c = 1; c < COLS - 1; ++c) {
                if (g_[r][c] != '#' || (r + c) % 2 == 0) continue;
                bool horiz = g_[r][c-1] != '#' && g_[r][c+1] != '#';
                bool vert  = g_[r-1][c] != '#' && g_[r+1][c] != '#';
                if ((horiz || vert) && rng() % 100 < 22) g_[r][c] = ' ';
            }
    }
};
