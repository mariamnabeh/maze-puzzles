#pragma once
#include "Pathfinder.h"

class Entity {
public:
    Pos pos{0, 0};
    Pos spawn{0, 0};
};

class Player : public Entity {
public:
    Dir  dir = Dir::None;
    Dir  want = Dir::None;
    bool mouthOpen = true;
    void reset() { pos = spawn; dir = want = Dir::None; mouthOpen = true; }
};

class Ghost : public Entity {
public:
    explicit Ghost(int id) : id(id) {}
    int  id;                       
    bool frightened = false;
    int  wait = 0;                 
    Pos  prev{-1, -1};             

    Pos nextStep(const Maze& m, const Player& pl) const {
        return frightened ? fleeStep(m, pl) : chaseStep(m, pl);
    }
    void reset() { pos = spawn; prev = {-1, -1}; frightened = false; }

private:
    Pos chaseStep(const Maze& m, const Player& pl) const {
        SearchResult sr;
        Pathfinder::bfs(m, pos, sr);
        Queue<Pos> path;
        if (Pathfinder::buildPath(sr, pos, pl.pos, path) && !path.empty()) return path.dequeue();
        return pos;
    }

    Pos fleeStep(const Maze& m, const Player& pl) const {
        SearchResult sr;
        Pathfinder::bfs(m, pl.pos, sr);
        Pos best = pos; int bestD = -1;
        for (int pass = 0; pass < 2 && bestD < 0; ++pass)
            for (int d = 0; d < 4; ++d) {
                Pos n{pos.r + DR[d], pos.c + DC[d]};
                if (!m.walkable(n)) continue;
                if (pass == 0 && n == prev) continue;
                if (sr.dist[n.r][n.c] > bestD) { bestD = sr.dist[n.r][n.c]; best = n; }
            }
        return best;
    }
};
