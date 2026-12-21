#pragma once
#include <cstdlib>
#include "Maze.h"
#include "DataStructures.h"

struct SearchResult {
    int dist[Maze::ROWS][Maze::COLS];
    Pos parent[Maze::ROWS][Maze::COLS];
    SearchResult() { reset(); }
    void reset() {
        for (int r = 0; r < Maze::ROWS; ++r)
            for (int c = 0; c < Maze::COLS; ++c) { dist[r][c] = -1; parent[r][c] = {-1, -1}; }
    }
    bool reached(Pos p) const { return dist[p.r][p.c] >= 0; }
};

namespace Pathfinder {

inline int manhattan(Pos a, Pos b) { return std::abs(a.r - b.r) + std::abs(a.c - b.c); }

inline void bfs(const Maze& m, Pos src, SearchResult& sr) {
    sr.reset();
    Queue<Pos> q;
    sr.dist[src.r][src.c] = 0;
    q.enqueue(src);
    while (!q.empty()) {
        Pos p = q.dequeue();
        for (int d = 0; d < 4; ++d) {
            Pos n{p.r + DR[d], p.c + DC[d]};
            if (!m.walkable(n)) continue;
            if (sr.dist[n.r][n.c] != -1) continue;
            sr.dist[n.r][n.c]   = sr.dist[p.r][p.c] + 1;
            sr.parent[n.r][n.c] = p;
            q.enqueue(n);
        }
    }
}

inline void floodFillRec(const Maze& m, Pos p, bool (&seen)[Maze::ROWS][Maze::COLS], int& count) {
    if (!m.walkable(p) || seen[p.r][p.c]) return;
    seen[p.r][p.c] = true;
    ++count;
    for (int d = 0; d < 4; ++d)
        floodFillRec(m, {p.r + DR[d], p.c + DC[d]}, seen, count);
}
inline int floodFillCount(const Maze& m, Pos start) {
    bool seen[Maze::ROWS][Maze::COLS] = {};
    int count = 0;
    floodFillRec(m, start, seen, count);
    return count;
}

inline bool buildPath(const SearchResult& sr, Pos src, Pos dst, Queue<Pos>& out) {
    if (!sr.reached(dst)) return false;
    Stack<Pos> st;
    Pos p = dst;
    while (p != src) {
        st.push(p);
        p = sr.parent[p.r][p.c];
        if (p.r < 0) return false;
    }
    while (!st.empty()) out.enqueue(st.pop());
    return true;
}

}
