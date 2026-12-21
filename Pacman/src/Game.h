#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include "Entities.h"
#include "Theme.h"
#include "Terminal.h"

inline unsigned randomSeed() {
    return std::random_device{}() ^
           static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count());
}

class Game {
public:
    explicit Game(unsigned seed = randomSeed()) : rng_(seed) {
        for (int i = 0; i < 4; ++i) ghosts_.emplace_back(i);
        buildMaze();
    }

    void run(Terminal& term) {
        showTitle(term);
        while (!quit_) {
            handleKey(term.poll());
            if (!paused_) update();
            term.show(render());
            if (over_ || won_) { Terminal::sleepMs(1500); term.poll(); waitKey(term); break; }
            Terminal::sleepMs(TICK_MS);
        }
    }

    void update() {
        if (over_ || won_) return;
        if (bannerTicks_ > 0) { --bannerTicks_; return; }
        ++tick_;
        playerBefore_ = player_.pos;
        for (size_t i = 0; i < ghosts_.size(); ++i) ghostBefore_[i] = ghosts_[i].pos;

        movePlayer();
        if (maze_.pelletsLeft() == 0) { won_ = true; banner_ = "YOU WIN - final score " + std::to_string(score_) + "  (press any key)"; return; }
        checkCollisions();
        if (over_ || bannerTicks_ > 0) return;
        moveGhosts();
        checkCollisions();
        if (over_) return;

        if (frightenedTicks_ > 0 && --frightenedTicks_ == 0) {
            for (auto& g : ghosts_) g.frightened = false;
            combo_ = 0;
        }
    }

    void handleKey(Key k) {
        switch (k) {
            case Key::Up:    player_.want = Dir::Up;    break;
            case Key::Down:  player_.want = Dir::Down;  break;
            case Key::Left:  player_.want = Dir::Left;  break;
            case Key::Right: player_.want = Dir::Right; break;
            case Key::Pause: paused_ = !paused_; break;
            case Key::Quit:  quit_ = true; break;
            default: break;
        }
    }

    std::string render() const {
        const Theme& th = theme();
        std::string out;
        out += "\033[1;93m PAC-MAN \033[0m\033[90m- DSA Maze Solver\033[0m   Score \033[1;97m" + std::to_string(score_) +
               "\033[0m   Lives ";
        for (int i = 0; i < lives_; ++i) out += "\033[91m\xE2\x99\xA5\033[0m ";
        if (paused_)   out += "  \033[1;93m[PAUSED]\033[0m";
        out += "\033[K\n";

        for (int r = 0; r < Maze::ROWS; ++r) {
            for (int c = 0; c < Maze::COLS; ++c) out += glyph(th, {r, c});
            out += "\033[K\n";
        }
        out += "\033[K\n";
        out += (bannerTicks_ > 0 || over_ || won_) ? "\033[1;93m  " + banner_ + "\033[0m\033[K\n" : "\033[K\n";
        out += "\033[90m  Move: arrows/WASD   SPACE pause   Q quit\033[0m\033[K\n";
        out += "\033[90m  All four ghosts chase you with BFS (breadth-first search).\033[0m\033[K\n";
        return out;
    }

    int  score() const  { return score_; }
    int  lives() const  { return lives_; }
    bool isOver() const { return over_; }
    bool isWon()  const { return won_; }
    const Maze& maze() const { return maze_; }

    Pos playerPosition() const { return player_.pos; }
    Dir playerDirection() const { return player_.dir; }
    bool playerMouthOpen() const { return player_.mouthOpen; }
    int ghostCount() const { return static_cast<int>(ghosts_.size()); }
    Pos ghostPosition(int i) const { return ghosts_[static_cast<size_t>(i)].pos; }
    bool ghostFrightened(int i) const { return ghosts_[static_cast<size_t>(i)].frightened; }
    bool isPaused() const { return paused_; }
    bool isQuitting() const { return quit_; }
    const std::string& bannerText() const { return banner_; }
    bool bannerVisible() const { return bannerTicks_ > 0; }

private:
    static constexpr int TICK_MS = 120;

    std::mt19937 rng_;
    Maze maze_;
    Player player_;
    std::vector<Ghost> ghosts_;

    int score_ = 0, lives_ = 3, tick_ = 0;
    int frightenedTicks_ = 0, combo_ = 0;
    int bannerTicks_ = 0;
    std::string banner_;
    bool paused_ = false, quit_ = false, over_ = false, won_ = false;
    Pos playerBefore_{0, 0};
    Pos ghostBefore_[4];

    void buildMaze() {
        do { maze_.generate(rng_); }
        while (Pathfinder::floodFillCount(maze_, maze_.playerStart()) != maze_.floorCount());

        SearchResult sr;
        Pathfinder::bfs(maze_, maze_.playerStart(), sr);
        std::vector<Pos> cells;
        for (int r = 0; r < Maze::ROWS; ++r)
            for (int c = 0; c < Maze::COLS; ++c)
                if (sr.dist[r][c] > 0) cells.push_back({r, c});
        std::sort(cells.begin(), cells.end(), [&](Pos a, Pos b) { return sr.dist[a.r][a.c] > sr.dist[b.r][b.c]; });
        std::vector<Pos> chosen;
        for (int minGap : {8, 5, 3, 0})
            for (Pos p : cells) {
                if (chosen.size() == 4) break;
                bool ok = true;
                for (Pos q : chosen) if (Pathfinder::manhattan(p, q) < minGap || p == q) ok = false;
                if (ok) chosen.push_back(p);
            }
        for (size_t i = 0; i < ghosts_.size(); ++i) ghosts_[i].spawn = chosen[i];

        maze_.fillPellets();
        player_.spawn = maze_.playerStart();
        resetPositions();
    }

    void resetPositions() {
        player_.reset();
        for (size_t i = 0; i < ghosts_.size(); ++i) { ghosts_[i].reset(); ghosts_[i].wait = (int)i * 12; }
        frightenedTicks_ = 0; combo_ = 0;
        playerBefore_ = player_.pos;
        for (size_t i = 0; i < ghosts_.size(); ++i) ghostBefore_[i] = ghosts_[i].pos;
    }

    bool canMove(Dir d) const {
        if (d == Dir::None) return false;
        return maze_.walkable({player_.pos.r + DR[di(d)], player_.pos.c + DC[di(d)]});
    }

    void movePlayer() {
        if (canMove(player_.want)) player_.dir = player_.want;
        if (canMove(player_.dir)) {
            player_.pos.r += DR[di(player_.dir)];
            player_.pos.c += DC[di(player_.dir)];
            player_.mouthOpen = !player_.mouthOpen;
            char eaten = maze_.eat(player_.pos);
            if (eaten == '.') score_ += 10;
            if (eaten == 'o') {
                score_ += 50;
                frightenedTicks_ = 55; combo_ = 0;
                for (auto& g : ghosts_) g.frightened = true;
            }
        }
    }

    bool ghostMovesThisTick(Ghost& g) const {
        if (g.wait > 0) { --g.wait; return false; }
        if (g.frightened) return tick_ % 2 == 0;
        return tick_ % 4 != 0;
    }

    void moveGhosts() {
        for (auto& g : ghosts_) {
            if (!ghostMovesThisTick(g)) continue;
            Pos nx = g.nextStep(maze_, player_);
            if (nx != g.pos) { g.prev = g.pos; g.pos = nx; }
        }
    }

    void checkCollisions() {
        for (size_t i = 0; i < ghosts_.size(); ++i) {
            Ghost& g = ghosts_[i];
            bool same  = g.pos == player_.pos;
            bool swap  = g.pos == playerBefore_ && player_.pos == ghostBefore_[i];
            if (!same && !swap) continue;
            if (g.frightened) {
                ++combo_;
                score_ += 100 * (1 << combo_);
                g.reset(); g.wait = 15;
            } else { loseLife(); return; }
        }
    }

    void loseLife() {
        if (--lives_ <= 0) { over_ = true; banner_ = "GAME OVER - final score " + std::to_string(score_) + "  (press any key)"; return; }
        resetPositions();
        banner_ = "OUCH! " + std::to_string(lives_) + (lives_ == 1 ? " life left" : " lives left");
        bannerTicks_ = 15;
    }

    std::string glyph(const Theme& th, Pos p) const {
        if (p == player_.pos) {
            int d = player_.dir == Dir::None ? 3 : di(player_.dir);
            return player_.mouthOpen ? th.pacOpen[d] : th.pacClosed;
        }
        for (auto& g : ghosts_) if (g.pos == p) {
            if (!g.frightened) return th.ghost[g.id];
            bool blink = frightenedTicks_ <= 15 && (frightenedTicks_ / 3) % 2 == 0;
            return blink ? th.scaredBlink : th.scared;
        }
        char ch = maze_.at(p);
        if (ch == '#') return th.wall;
        if (ch == '.') return th.dot;
        if (ch == 'o') return th.power;
        return th.floor;
    }

    void showTitle(Terminal& term) {
        term.clear();
        term.show(
            "\n\033[1;93m   PAC-MAN  -  DSA Maze Solver\033[0m\n\n"
            "   The maze is a GRAPH. All four ghosts hunt you with BFS\n"
            "   (breadth-first search with a QUEUE), so they always take the shortest path.\n\n"
            "   Move: arrows / WASD     SPACE pause     Q quit\n\n"
            "   Press any key to start...\n");
        waitKey(term);
        term.clear();
    }
    void waitKey(Terminal& term) {
        while (term.poll() == Key::None) Terminal::sleepMs(30);
    }
};
