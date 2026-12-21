#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOGDI
        #define NOGDI
    #endif
    #ifndef NOUSER
        #define NOUSER
    #endif
#endif
#include "Game.h"
#include "raylib.h"
#include <memory>
#include <string>

namespace {
constexpr int SCREEN_W = 1120;
constexpr int SCREEN_H = 820;
constexpr int TILE = 27;
constexpr int MAZE_X = (SCREEN_W - Maze::COLS * TILE) / 2;
constexpr int MAZE_Y = 145;
constexpr Color BG       = { 8, 12, 30, 255 };
constexpr Color PANEL    = { 16, 23, 48, 255 };
constexpr Color WALL     = { 31, 75, 180, 255 };
constexpr Color WALL_HI  = { 47, 111, 236, 255 };
constexpr Color PACMAN_YELLOW = { 255, 220, 45, 255 };
constexpr Color MUTED    = { 145, 161, 195, 255 };

void label(const char* text, int x, int y, int size, Color color) {
    DrawText(text, x, y, size, color);
}

void drawPacman(Vector2 center, Dir direction, bool mouthOpen) {
    DrawCircleV(center, TILE * 0.39f, PACMAN_YELLOW);
    if (!mouthOpen) return;
    Vector2 tip = center;
    float a = 0.0f;
    switch (direction) {
        case Dir::Up:    a = -90.0f; break;
        case Dir::Down:  a = 90.0f; break;
        case Dir::Left:  a = 180.0f; break;
        case Dir::Right:
        case Dir::None:  a = 0.0f; break;
    }
    float rad = a * DEG2RAD;
    Vector2 p1 = {center.x + cosf(rad - 0.48f) * TILE * 0.48f,
                  center.y + sinf(rad - 0.48f) * TILE * 0.48f};
    Vector2 p2 = {center.x + cosf(rad + 0.48f) * TILE * 0.48f,
                  center.y + sinf(rad + 0.48f) * TILE * 0.48f};
    DrawTriangle(center, p1, p2, BG);
    (void)tip;
}

void drawGhost(Vector2 c, Color color, bool scared) {
    if (scared) color = {65, 105, 235, 255};
    float r = TILE * 0.36f;
    DrawCircle((int)c.x, (int)(c.y - 1), (int)r, color);
    DrawRectangle((int)(c.x-r), (int)(c.y-1), (int)(2*r), (int)(r+7), color);
    for (int i = 0; i < 3; ++i)
        DrawCircle((int)(c.x-r + 5 + i*9), (int)(c.y+r+3), 5, BG);
    DrawCircle((int)(c.x-4), (int)(c.y-2), 3, RAYWHITE);
    DrawCircle((int)(c.x+5), (int)(c.y-2), 3, RAYWHITE);
    DrawCircle((int)(c.x-3), (int)(c.y-1), 1.5f, DARKBLUE);
    DrawCircle((int)(c.x+6), (int)(c.y-1), 1.5f, DARKBLUE);
}

void drawGame(const Game& game) {
    ClearBackground(BG);

    label("PAC-MAN", 38, 24, 34, PACMAN_YELLOW);
    label("DSA MAZE ARCADE", 220, 37, 15, MUTED);
    DrawRectangleRounded({36, 78, 1048, 52}, 0.25f, 8, PANEL);

    label(TextFormat("SCORE  %06i", game.score()), 58, 94, 19, RAYWHITE);
    label(TextFormat("LEVEL  %02i", game.level()), 330, 94, 19, PACMAN_YELLOW);
    label("LIVES", 535, 94, 17, MUTED);
    for (int i = 0; i < game.lives(); ++i)
        DrawCircle(615 + i*25, 104, 8, PACMAN_YELLOW);

    const char* mode = game.botEnabled() ? "BFS AUTOPILOT: ON" :
                       game.hintEnabled() ? "BFS HINT: ON" : "MANUAL MODE";
    label(mode, 820, 96, 15, game.botEnabled() ? LIME : SKYBLUE);

    DrawRectangleRounded({MAZE_X-9.0f, MAZE_Y-9.0f,
                          Maze::COLS*TILE+18.0f, Maze::ROWS*TILE+18.0f},
                         0.08f, 8, {12, 20, 47, 255});

    for (int r = 0; r < Maze::ROWS; ++r) {
        for (int c = 0; c < Maze::COLS; ++c) {
            Pos p{r,c};
            int x = MAZE_X + c*TILE, y = MAZE_Y + r*TILE;
            char cell = game.maze().at(p);
            if (cell == '#') {
                DrawRectangleRounded({(float)x+1, (float)y+1, TILE-2.0f, TILE-2.0f},
                                     0.22f, 4, WALL);
                DrawRectangleLinesEx({(float)x+3, (float)y+3, TILE-6.0f, TILE-6.0f},
                                     1.0f, WALL_HI);
            } else {
                if (game.hintAt(r,c))
                    DrawCircle(x+TILE/2, y+TILE/2, 5, {55, 225, 135, 210});
                else if (cell == '.')
                    DrawCircle(x+TILE/2, y+TILE/2, 2.5f, {245, 225, 190, 255});
                else if (cell == 'o')
                    DrawCircle(x+TILE/2, y+TILE/2, 6.0f, PACMAN_YELLOW);
            }
        }
    }

    const Color ghostColors[4] = {RED, PINK, SKYBLUE, ORANGE};
    for (int i = 0; i < game.ghostCount(); ++i) {
        Pos p = game.ghostPosition(i);
        Vector2 center = {(float)(MAZE_X+p.c*TILE+TILE/2),
                          (float)(MAZE_Y+p.r*TILE+TILE/2)};
        drawGhost(center, ghostColors[i], game.ghostFrightened(i));
    }

    Pos pac = game.playerPosition();
    drawPacman({(float)(MAZE_X+pac.c*TILE+TILE/2),
                (float)(MAZE_Y+pac.r*TILE+TILE/2)},
               game.playerDirection(), game.playerMouthOpen());

    DrawRectangleRounded({36, 735, 1048, 54}, 0.2f, 8, PANEL);
    label("MOVE", 55, 753, 13, PACMAN_YELLOW);
    label("ARROWS / WASD", 110, 753, 13, RAYWHITE);
    label("H  HINT", 305, 753, 13, RAYWHITE);
    label("B  AUTOPILOT", 420, 753, 13, RAYWHITE);
    label("SPACE  PAUSE", 610, 753, 13, RAYWHITE);
    label("R  RESTART", 810, 753, 13, RAYWHITE);
    label("ESC  QUIT", 965, 753, 13, RAYWHITE);

    if (game.isPaused() || game.isOver() || game.bannerVisible()) {
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, {3, 5, 15, 145});
        const char* title = game.isOver() ? "GAME OVER" :
                            game.isPaused() ? "PAUSED" : game.bannerText().c_str();
        int fontSize = game.isOver() || game.isPaused() ? 42 : 25;
        int width = MeasureText(title, fontSize);
        DrawRectangleRounded({(SCREEN_W-width-100)/2.0f, 345,
                              (float)width+100, 100}, 0.2f, 8, PANEL);
        label(title, (SCREEN_W-width)/2, 375, fontSize, PACMAN_YELLOW);
        if (game.isOver())
            label("Press R to play again", 430, 435, 18, RAYWHITE);
        else if (game.isPaused())
            label("Press SPACE to resume", 430, 435, 18, RAYWHITE);
    }
}

Key readGameKey() {
    if (IsKeyPressed(KEY_UP)    || IsKeyPressed(KEY_W)) return Key::Up;
    if (IsKeyPressed(KEY_DOWN)  || IsKeyPressed(KEY_S)) return Key::Down;
    if (IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A)) return Key::Left;
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) return Key::Right;
    if (IsKeyPressed(KEY_H)) return Key::Hint;
    if (IsKeyPressed(KEY_B)) return Key::Bot;
    if (IsKeyPressed(KEY_T)) return Key::Theme;
    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_P)) return Key::Pause;
    if (IsKeyPressed(KEY_ESCAPE)) return Key::Quit;
    return Key::None;
}
}

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "Pac-Man - C++ DSA Maze Arcade");
    SetTargetFPS(60);

    auto game = std::make_unique<Game>();
    float tickAccumulator = 0.0f;
    constexpr float GAME_TICK = 0.120f;

    while (!WindowShouldClose() && !game->isQuitting()) {
        Key key = readGameKey();
        if (key != Key::None) game->handleKey(key);
        if (IsKeyPressed(KEY_R)) {
            game = std::make_unique<Game>();
            tickAccumulator = 0.0f;
        }

        float dt = GetFrameTime();
        if (!game->isPaused() && !game->isOver()) {
            tickAccumulator += dt;
            while (tickAccumulator >= GAME_TICK) {
                game->update();
                tickAccumulator -= GAME_TICK;
            }
        }

        BeginDrawing();
        drawGame(*game);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
