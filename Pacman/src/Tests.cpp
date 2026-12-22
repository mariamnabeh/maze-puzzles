#include <iostream>
#include <set>
#include <string>
#include <random>
#include <vector>
#include <memory>
#include <algorithm>
#include <chrono>
#include <thread>
#include <type_traits>
#include <cstdlib>
#ifdef _WIN32
  #include <windows.h>
  #include <conio.h>
#else
  #include <termios.h>
  #include <unistd.h>
  #include <sys/select.h>
  #include <csignal>
#endif
#define private public
#include "Game.h"
#undef private

static int failures = 0, checks = 0;
#define CHECK(cond, msg) do { ++checks; if (!(cond)) { ++failures; std::cout << "FAIL: " << msg << "  (" #cond ")\n"; } } while (0)

static Pos randomFloor(const Maze& m, std::mt19937& rng) {
    for (;;) { Pos p{(int)(rng() % Maze::ROWS), (int)(rng() % Maze::COLS)}; if (m.walkable(p)) return p; }
}

static void testMazes() {
    std::mt19937 rng(2024);
    for (int i = 0; i < 500; ++i) {
        Maze m; m.generate(rng); m.fillPellets();
        Pos s = m.playerStart();
        CHECK(m.walkable(s), "player start is walkable");
        CHECK(Pathfinder::floodFillCount(m, s) == m.floorCount(), "flood fill reaches every floor cell");
        SearchResult sr; Pathfinder::bfs(m, s, sr);
        int pellets = 0, power = 0; bool allReachable = true;
        for (int r = 0; r < Maze::ROWS; ++r)
            for (int c = 0; c < Maze::COLS; ++c) {
                char ch = m.at({r, c});
                if (ch == '.' || ch == 'o') { ++pellets; if (!sr.reached({r, c})) allReachable = false; }
                if (ch == 'o') ++power;
                if ((r == 0 || c == 0 || r == Maze::ROWS - 1 || c == Maze::COLS - 1)) CHECK(ch == '#', "border is wall");
            }
        CHECK(allReachable, "every pellet reachable from Pac-Man");
        CHECK(pellets == m.pelletsLeft(), "pellet counter matches the grid");
        CHECK(m.at(s) == ' ', "no pellet under Pac-Man's start");
        CHECK(power == 4, "four power pellets");
    }
}

static void testGhostsUseBfs() {
    static_assert(!std::is_polymorphic<Ghost>::value, "Ghost must have no virtual behaviour (no per-ghost algorithms)");
    std::mt19937 rng(7);
    for (int i = 0; i < 300; ++i) {
        Maze m; m.generate(rng);
        Player pl; pl.pos = randomFloor(m, rng); pl.dir = Dir::Right;
        SearchResult fromPlayer; Pathfinder::bfs(m, pl.pos, fromPlayer);
        for (int id = 0; id < 4; ++id) {
            Ghost g(id); g.pos = g.spawn = randomFloor(m, rng);
            if (g.pos == pl.pos) continue;
            Pos n = g.nextStep(m, pl);
            CHECK(m.walkable(n) && Pathfinder::manhattan(n, g.pos) == 1, "ghost steps to an adjacent free cell");
            CHECK(fromPlayer.dist[n.r][n.c] == fromPlayer.dist[g.pos.r][g.pos.c] - 1, "ghost step lies on a shortest path to Pac-Man");
            Ghost twin(3 - id); twin.pos = g.pos;
            CHECK(twin.nextStep(m, pl) == n, "ghost id does not change behaviour");
        }
    }
    Maze m; m.generate(rng);
    Player pl; pl.pos = m.playerStart();
    Ghost g(0); g.pos = g.spawn = randomFloor(m, rng); g.frightened = true;
    SearchResult sr; Pathfinder::bfs(m, pl.pos, sr);
    Pos n = g.nextStep(m, pl);
    CHECK(m.walkable(n), "frightened ghost picks a legal cell");
    (void)sr;
}

static void testGamePlacement() {
    int minDist = 1000;
    for (unsigned seed = 1; seed <= 300; ++seed) {
        Game g(seed);
        std::set<std::pair<int,int>> spawns;
        SearchResult sr; Pathfinder::bfs(g.maze_, g.player_.pos, sr);
        CHECK(g.maze_.walkable(g.player_.pos), "Pac-Man placed on a free cell");
        CHECK(g.ghosts_.size() == 4, "four ghosts");
        for (auto& gh : g.ghosts_) {
            CHECK(g.maze_.walkable(gh.pos), "ghost placed on a free cell");
            CHECK(sr.reached(gh.pos), "ghost can reach Pac-Man's area");
            CHECK(gh.pos != g.player_.pos, "ghost does not start on Pac-Man");
            CHECK(sr.dist[gh.pos.r][gh.pos.c] >= 10, "ghost starts far away (by path) from Pac-Man");
            minDist = std::min(minDist, sr.dist[gh.pos.r][gh.pos.c]);
            spawns.insert({gh.pos.r, gh.pos.c});
        }
        CHECK(spawns.size() == 4, "ghost spawns are distinct");
        CHECK(!g.isOver() && !g.isWon() && g.lives() == 3 && g.score() == 0, "fresh game state");
    }
    std::cout << "   (shortest ghost start distance over 300 games: " << minDist << " steps)\n";
}

static void testRestartRandom() {
    std::set<std::string> mazes;
    for (int i = 0; i < 30; ++i) {
        Game g;
        std::string s;
        for (int r = 0; r < Maze::ROWS; ++r) for (int c = 0; c < Maze::COLS; ++c) s += g.maze_.at({r, c}) == '#' ? '#' : ' ';
        mazes.insert(s);
    }
    CHECK(mazes.size() >= 29, "30 default-constructed games give (almost) 30 different mazes");
}

static Dir freeDirFrom(const Game& g) {
    for (int d = 0; d < 4; ++d) if (g.maze_.walkable({g.player_.pos.r + DR[d], g.player_.pos.c + DC[d]})) return static_cast<Dir>(d);
    return Dir::None;
}

static void testMovementAndScore() {
    Game g(11);
    Pos start = g.player_.pos;
    CHECK(!g.maze_.walkable({start.r + 1, start.c}), "cell below the start is a wall");
    g.handleKey(Key::Down); g.update();
    CHECK(g.playerPosition() == start, "Pac-Man cannot walk into a wall");

    Dir d = freeDirFrom(g);
    Key k = d == Dir::Up ? Key::Up : d == Dir::Left ? Key::Left : d == Dir::Right ? Key::Right : Key::Down;
    Pos target{start.r + DR[di(d)], start.c + DC[di(d)]};
    char before = g.maze_.at(target);
    int pellets = g.maze_.pelletsLeft();
    g.handleKey(k); g.update();
    CHECK(g.playerPosition() == target, "Pac-Man moves one cell per tick");
    CHECK(before == '.' && g.score() == 10 && g.maze_.pelletsLeft() == pellets - 1, "eating a pellet gives +10 and lowers the counter");

    g.handleKey(Key::Pause); CHECK(g.isPaused(), "pause on");
    g.handleKey(Key::Pause); CHECK(!g.isPaused(), "pause off");
}

static void testLivesAndGameOver() {
    Game g(21);
    Pos start = g.player_.pos;
    Dir d = freeDirFrom(g);
    Key k = d == Dir::Up ? Key::Up : d == Dir::Left ? Key::Left : d == Dir::Right ? Key::Right : Key::Down;
    g.ghosts_[0].pos = {start.r + DR[di(d)], start.c + DC[di(d)]};        // wait for Pac-Man
    g.handleKey(k); g.update();
    CHECK(g.lives() == 3 - 1, "touching a ghost costs one life");
    CHECK(g.playerPosition() == start, "positions reset after losing a life");
    CHECK(g.bannerVisible(), "banner shown after losing a life");

    Game idle(5);                                // Pac-Man stands still: the BFS ghosts must hunt him down
    int lastLives = 3, ticks = 0;
    while (!idle.isOver() && ticks < 20000) { idle.update(); ++ticks; CHECK(idle.lives() <= lastLives, "lives never increase"); lastLives = idle.lives(); }
    CHECK(idle.isOver() && idle.lives() == 0, "ghosts reach a standing player until game over");
    int s = idle.score(); idle.update(); CHECK(idle.score() == s && idle.isOver(), "nothing changes after game over");
}

static void testPowerPellet() {
    Game g(31);
    Pos start = g.player_.pos;
    Dir d = freeDirFrom(g);
    Key k = d == Dir::Up ? Key::Up : d == Dir::Left ? Key::Left : d == Dir::Right ? Key::Right : Key::Down;
    Pos target{start.r + DR[di(d)], start.c + DC[di(d)]};
    g.maze_.g_[target.r][target.c] = 'o';        // put a power pellet next to Pac-Man
    g.handleKey(k); g.update();
    CHECK(g.score() >= 50 && g.ghosts_[0].frightened, "power pellet frightens the ghosts");
    g.ghosts_[1].pos = {target.r, target.c};     // a frightened ghost steps onto Pac-Man's cell
    g.ghosts_[1].prev = g.ghosts_[1].pos;
    int before = g.score();
    g.checkCollisions();
    CHECK(g.score() == before + 200 && g.lives() == 3, "eating a frightened ghost gives 200 and costs no life");
    CHECK(g.ghosts_[1].pos == g.ghosts_[1].spawn, "eaten ghost returns to its spawn");
}

static void testWin() {
    Game g(41);
    Pos start = g.player_.pos;
    Dir d = freeDirFrom(g);
    Key k = d == Dir::Up ? Key::Up : d == Dir::Left ? Key::Left : d == Dir::Right ? Key::Right : Key::Down;
    Pos target{start.r + DR[di(d)], start.c + DC[di(d)]};
    for (int r = 0; r < Maze::ROWS; ++r)
        for (int c = 0; c < Maze::COLS; ++c) if (!(Pos{r, c} == target)) g.maze_.eat({r, c});
    CHECK(g.maze_.pelletsLeft() == 1, "one pellet left");
    g.handleKey(k); g.update();
    CHECK(g.isWon() && !g.isOver() && g.maze_.pelletsLeft() == 0, "eating the last pellet wins the game");
    int s = g.score(); g.update(); CHECK(g.score() == s && g.isWon(), "nothing changes after winning");
}

static void testRandomPlay() {
    std::mt19937 rng(99);
    for (int game = 0; game < 40; ++game) {
        Game g(1000 + game);
        for (int t = 0; t < 3000 && !g.isOver() && !g.isWon(); ++t) {
            if (t % 3 == 0) g.handleKey(std::vector<Key>{Key::Up, Key::Down, Key::Left, Key::Right}[rng() % 4]);
            g.update();
            CHECK(g.maze_.walkable(g.player_.pos), "Pac-Man always on a free cell");
            for (auto& gh : g.ghosts_) CHECK(g.maze_.walkable(gh.pos), "ghosts always on free cells");
            CHECK(g.lives() >= 0 && g.lives() <= 3 && g.score() >= 0, "lives and score stay in range");
        }
    }
}

int main() {
    testMazes();            std::cout << "mazes ............. done\n";
    testGhostsUseBfs();     std::cout << "ghost BFS ......... done\n";
    testGamePlacement();    std::cout << "placement ......... done\n";
    testRestartRandom();    std::cout << "random restart .... done\n";
    testMovementAndScore(); std::cout << "movement / score .. done\n";
    testLivesAndGameOver(); std::cout << "lives / game over . done\n";
    testPowerPellet();      std::cout << "power pellet ...... done\n";
    testWin();              std::cout << "win ............... done\n";
    testRandomPlay();       std::cout << "random play ....... done\n";
    std::cout << "\n" << checks << " checks, " << failures << " failed\n";
    return failures ? 1 : 0;
}
