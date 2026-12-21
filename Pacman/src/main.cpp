#include <iostream>
#include <cstring>
#include <chrono>
#include "Game.h"

static int selfTest() {
    std::mt19937 rng(1234);
    int failures = 0;

    for (int i = 0; i < 300; ++i) {
        Maze m; m.generate(rng);
        Pos s = m.playerStart();
        if (Pathfinder::floodFillCount(m, s) != m.floorCount()) { ++failures; std::cout << "maze not connected!\n"; }
        SearchResult bfsR, itR, recR;
        Pathfinder::bfs(m, s, bfsR);
        for (int k = 0; k < 5; ++k) {
            Pos t{1 + 2 * (int)(rng() % 10), 1 + 2 * (int)(rng() % 15)};
            bool a = Pathfinder::dfsIterative(m, s, t, itR);
            bool b = Pathfinder::dfsRecursive(m, s, t, recR);
            if (!a || !b || !bfsR.reached(t)) { ++failures; std::cout << "path not found!\n"; continue; }
            Queue<Pos> pb, pi, pr;
            Pathfinder::buildPath(bfsR, s, t, pb);
            Pathfinder::buildPath(itR, s, t, pi);
            Pathfinder::buildPath(recR, s, t, pr);
            if (pb.size() != bfsR.dist[t.r][t.c]) { ++failures; std::cout << "bfs path length != dist\n"; }
            if (pb.size() > pi.size() || pb.size() > pr.size()) { ++failures; std::cout << "BFS not shortest!\n"; }
        }
    }
    std::cout << "algorithm tests : " << (failures ? "FAILED" : "OK") << "\n";

    Game g(7);
    g.setBot(true);
    int maxLevel = 1;
    for (int t = 0; t < 6000 && !g.isOver(); ++t) { g.update(); maxLevel = std::max(maxLevel, g.level()); }
    std::cout << "simulation      : score=" << g.score() << " level=" << g.level()
              << " lives=" << g.lives() << (g.isOver() ? " (game over)" : "") << "\n";
    std::cout << "\n" << g.render() << "\n";
    return failures ? 1 : 0;
}

static int bench() {
    using clock = std::chrono::steady_clock;
    std::mt19937 rng(99);
    const int MAZES = 300, PAIRS = 10;
    double len[3] = {0,0,0}, vis[3] = {0,0,0}, us[3] = {0,0,0};
    int n = 0;
    for (int i = 0; i < MAZES; ++i) {
        Maze m; m.generate(rng);
        for (int k = 0; k < PAIRS; ++k) {
            Pos s{1 + 2 * (int)(rng() % 10), 1 + 2 * (int)(rng() % 15)};
            Pos t{1 + 2 * (int)(rng() % 10), 1 + 2 * (int)(rng() % 15)};
            for (int algo = 0; algo < 3; ++algo) {
                SearchResult sr; Queue<Pos> path;
                auto t0 = clock::now();
                if (algo == 0) Pathfinder::bfs(m, s, sr);
                if (algo == 1) Pathfinder::dfsIterative(m, s, t, sr);
                if (algo == 2) Pathfinder::dfsRecursive(m, s, t, sr);
                auto t1 = clock::now();
                Pathfinder::buildPath(sr, s, t, path);
                len[algo] += path.size(); vis[algo] += sr.visitedCount();
                us[algo]  += std::chrono::duration<double, std::micro>(t1 - t0).count();
            }
            ++n;
        }
    }
    const char* names[3] = {"BFS (queue)", "DFS iterative (stack)", "DFS recursive"};
    std::cout << "Averages over " << n << " random start/goal pairs on " << MAZES << " mazes ("
              << Maze::ROWS << "x" << Maze::COLS << ")\n\n";
    std::printf("%-24s %12s %16s %12s\n", "algorithm", "path length", "cells visited", "time (us)");
    for (int a = 0; a < 3; ++a)
        std::printf("%-24s %12.1f %16.1f %12.1f\n", names[a], len[a] / n, vis[a] / n, us[a] / n);
    std::cout << "\nNote: BFS here explores the WHOLE maze (we reuse it for many targets), so its\n"
                 "'cells visited' is the full V; its path is always the shortest.\n";
    return 0;
}

int main(int argc, char** argv) {
    unsigned seed = std::random_device{}();
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--test"))  return selfTest();
        if (!std::strcmp(argv[i], "--bench")) return bench();
        if (!std::strcmp(argv[i], "--seed") && i + 1 < argc) seed = (unsigned)std::atoi(argv[++i]);
    }
    Terminal term;
    Game game(seed);
    game.run(term);
    return 0;
}
