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
    int  visitedCount() const {
        int n = 0;
        for (int r = 0; r < Maze::ROWS; ++r)
            for (int c = 0; c < Maze::COLS; ++c) if (dist[r][c] >= 0) ++n;
        return n;
    }
};

namespace Pathfinder {

inline int manhattan(Pos a, Pos b) { return std::abs(a.r - b.r) + std::abs(a.c - b.c); }

inline void bfs(const Maze& m, Pos src, SearchResult& sr,
                const bool (*blocked)[Maze::COLS] = nullptr) {
    sr.reset();
    Queue<Pos> q;
    sr.dist[src.r][src.c] = 0;
    q.enqueue(src);
    while (!q.empty()) {
        Pos p = q.dequeue();
        for (int d = 0; d < 4; ++d) {
            Pos n{p.r + DR[d], p.c + DC[d]};
            if (!m.walkable(n)) continue;
            if (blocked && blocked[n.r][n.c]) continue;
            if (sr.dist[n.r][n.c] != -1) continue;
            sr.dist[n.r][n.c]   = sr.dist[p.r][p.c] + 1;
            sr.parent[n.r][n.c] = p;
            q.enqueue(n);
        }
    }
}

inline int orderedNeighbors(const Maze& m, Pos cur, Pos target, Pos avoid, Pos out[4]) {
    int k = 0;
    for (int d = 0; d < 4; ++d) {
        Pos n{cur.r + DR[d], cur.c + DC[d]};
        if (m.walkable(n) && n != avoid) out[k++] = n;
    }
    for (int i = 1; i < k; ++i) {
        Pos key = out[i]; int j = i - 1;
        while (j >= 0 && manhattan(out[j], target) > manhattan(key, target)) { out[j + 1] = out[j]; --j; }
        out[j + 1] = key;
    }
    return k;
}

inline bool dfsIterative(const Maze& m, Pos src, Pos dst, SearchResult& sr, Pos avoid = {-1, -1}) {
    sr.reset();
    struct Frame { Pos p; Pos from; };
    Stack<Frame> st;
    st.push({src, {-1, -1}});
    while (!st.empty()) {
        Frame f = st.pop();
        if (sr.dist[f.p.r][f.p.c] != -1) continue;
        sr.dist[f.p.r][f.p.c]   = (f.from.r < 0) ? 0 : sr.dist[f.from.r][f.from.c] + 1;
        sr.parent[f.p.r][f.p.c] = f.from;
        if (f.p == dst) return true;
        Pos nb[4];
        int k = orderedNeighbors(m, f.p, dst, avoid, nb);
        for (int i = k - 1; i >= 0; --i)
            if (sr.dist[nb[i].r][nb[i].c] == -1) st.push({nb[i], f.p});
    }
    return false;
}

inline bool dfsRecursiveImpl(const Maze& m, Pos cur, Pos dst, SearchResult& sr, Pos avoid, int depth) {
    sr.dist[cur.r][cur.c] = depth;
    if (cur == dst) return true;
    Pos nb[4];
    int k = orderedNeighbors(m, cur, dst, avoid, nb);
    for (int i = 0; i < k; ++i) {
        if (sr.dist[nb[i].r][nb[i].c] != -1) continue;
        sr.parent[nb[i].r][nb[i].c] = cur;
        if (dfsRecursiveImpl(m, nb[i], dst, sr, avoid, depth + 1))
            return true;
    }
    return false;
}
inline bool dfsRecursive(const Maze& m, Pos src, Pos dst, SearchResult& sr, Pos avoid = {-1, -1}) {
    sr.reset();
    return dfsRecursiveImpl(m, src, dst, sr, avoid, 0);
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

inline Dir dirFromDelta(Pos from, Pos to) {
    for (int d = 0; d < 4; ++d) if (from.r + DR[d] == to.r && from.c + DC[d] == to.c) return static_cast<Dir>(d);
    return Dir::None;
}

}
