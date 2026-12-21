#pragma once
#include "Pathfinder.h"

class Entity {
public:
    Pos pos{0, 0};
    Pos spawn{0, 0};
    virtual ~Entity() {}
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

    virtual const char* name() const = 0;

    Pos nextStep(const Maze& m, const Player& pl) {
        if (frightened) return fleeStep(m, pl);
        return hunt(m, pl);
    }
    void reset() { pos = spawn; prev = {-1, -1}; frightened = false; }

protected:
    virtual Pos hunt(const Maze& m, const Player& pl) = 0;

    Pos bfsStep(const Maze& m, Pos target) const {
        SearchResult sr;
        Pathfinder::bfs(m, pos, sr);
        return firstStepOf(sr, target);
    }
    Pos firstStepOf(const SearchResult& sr, Pos target) const {
        Queue<Pos> path;
        if (Pathfinder::buildPath(sr, pos, target, path) && !path.empty()) return path.dequeue();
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

class Blinky : public Ghost {
public:
    using Ghost::Ghost;
    const char* name() const override { return "Blinky (BFS)"; }
protected:
    Pos hunt(const Maze& m, const Player& pl) override { return bfsStep(m, pl.pos); }
};

class Pinky : public Ghost {
public:
    using Ghost::Ghost;
    const char* name() const override { return "Pinky (BFS ambush)"; }
protected:
    Pos hunt(const Maze& m, const Player& pl) override {
        Pos target = pl.pos;
        if (pl.dir != Dir::None)
            for (int i = 0; i < 4; ++i) {
                Pos n{target.r + DR[di(pl.dir)], target.c + DC[di(pl.dir)]};
                if (!m.walkable(n)) break;
                target = n;
            }
        return bfsStep(m, target);
    }
};

class Inky : public Ghost {
public:
    using Ghost::Ghost;
    const char* name() const override { return "Inky (stack DFS)"; }
protected:
    Pos hunt(const Maze& m, const Player& pl) override {
        SearchResult sr;
        if (Pathfinder::dfsIterative(m, pos, pl.pos, sr, prev))
            return firstStepOf(sr, pl.pos);
        return bfsStep(m, pl.pos);
    }
};

class Clyde : public Ghost {
public:
    using Ghost::Ghost;
    const char* name() const override { return "Clyde (recursive DFS)"; }
protected:
    Pos hunt(const Maze& m, const Player& pl) override {
        Pos corner{Maze::ROWS - 2, 1};
        Pos target = (Pathfinder::manhattan(pos, pl.pos) > 8) ? pl.pos : corner;
        if (target == pos) target = pl.pos;
        SearchResult sr;
        if (Pathfinder::dfsRecursive(m, pos, target, sr, prev))
            return firstStepOf(sr, target);
        return bfsStep(m, target);
    }
};
