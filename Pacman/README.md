# PAC-MAN — DSA Maze Arcade

A Pac-Man-inspired maze game built in **C++17**, featuring a graphical desktop interface powered by **raylib**. The maze is generated procedurally, pellets are scattered throughout it, and four ghosts chase the player using different graph-search strategies.

The project is designed to demonstrate how core **Data Structures and Algorithms (DSA)** concepts can be used in an interactive game—not just in isolated examples.

## Game overview

- Navigate a procedurally generated maze and collect all the pellets.
- Avoid four ghosts, each driven by a different pathfinding strategy.
- Collect the larger power pellets to frighten the ghosts temporarily. While frightened, ghosts try to move away from the player.
- Earn points, survive with your available lives, and advance through increasingly challenging levels.
- Use the optional BFS hint or let the BFS autopilot guide Pac-Man toward pellets.

The maze is represented as a grid graph: each walkable cell is a vertex, and valid up/down/left/right moves are edges. Walls block movement.

## Meet the ghosts: four search strategies

Each ghost has its own hunting behaviour. The algorithms search the maze graph, but their different search strategies and target-selection rules make them behave differently.

| Ghost | Algorithm | How it behaves |
|---|---|---|
| **Blinky** | Breadth-First Search (BFS) | Searches outward from its current position and follows the reconstructed shortest path to the player's current position. |
| **Pinky** | BFS with an ambush target | Aims up to four walkable cells ahead of the player's current direction, then uses BFS to find a shortest path to that predicted position. |
| **Inky** | Iterative Depth-First Search (DFS) | Uses a custom stack to explore the maze iteratively. Its neighbor ordering prefers cells closer to the target by Manhattan distance. If the DFS cannot reach the target, it falls back to BFS. |
| **Clyde** | Recursive Depth-First Search (DFS) | Uses recursive DFS. When far from Pac-Man (Manhattan distance greater than 8), it targets the player; when close, it targets a corner of the maze. It falls back to BFS if needed. |

When a power pellet is collected, the ghosts switch to a frightened state. They use BFS distance information to choose a neighboring cell that is farther from Pac-Man, rather than following their normal hunting strategy.

## Other algorithms and DSA concepts

### BFS hint and autopilot
- **Hint (H):** BFS finds the nearest remaining pellet and reconstructs a route to it. The route is highlighted in the maze.
- **Autopilot (B):** BFS searches for a nearby pellet while treating areas close to non-frightened ghosts as dangerous. If it cannot find a suitable pellet route, it chooses a legal move that increases its distance from the nearest active ghost.

### Maze generation and validation
- **Recursive backtracking:** Generates the maze by carving passages through a grid.
- **Maze braiding:** Opens selected additional passages to create loops and reduce the number of dead ends.
- **Recursive flood fill:** Checks that all walkable cells are connected before a generated maze is accepted.

### Custom data structures
- **Queue:** A circular-array queue used by BFS.
- **Stack:** A dynamically growing array-based stack used by iterative DFS and path reconstruction.

BFS stores distances and parent links. Once a target is reached, the parent links are used to reconstruct the route.

## Controls

| Key | Action |
|---|---|
| Arrow keys / W A S D | Move Pac-Man |
| H | Toggle the BFS route hint |
| B | Toggle BFS autopilot |
| Space / P | Pause or resume |
| R | Restart the graphical game |
| Esc | Quit the graphical game |

## Project structure

```text
pacman-dsa/
├── Makefile
├── README.md
└── src/
    ├── DataStructures.h   # Custom Queue and Stack
    ├── Entities.h         # Player, Ghost base class, and four ghost strategies
    ├── Game.h             # Shared game rules, movement, scoring, and AI
    ├── Maze.h             # Maze representation and generation
    ├── Pathfinder.h       # BFS, iterative DFS, recursive DFS, flood fill, path building
    ├── RaylibMain.cpp     # Raylib desktop GUI
    ├── Terminal.h         # Terminal input/output support
    ├── Theme.h            # Terminal visual themes
    └── main.cpp           # Terminal frontend entry point
```

The **game logic and algorithms remain in C++**. `RaylibMain.cpp` is the graphical frontend: it draws the game and translates keyboard input into commands for the shared `Game` class.

## Build and run (Windows with MSYS2 UCRT64)

### 1. Install the required tools

Open the **MSYS2 UCRT64** terminal and install the compiler, raylib, pkg-config, and make:

```bash
pacman -Syu
```

If MSYS2 asks you to close the terminal, close it, reopen **MSYS2 UCRT64**, then run:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib mingw-w64-ucrt-x86_64-pkgconf make
```

### 2. Open the project directory

In the UCRT64 terminal, navigate to the folder containing this README and the Makefile. For example, if the project is in `D:\Downloads\pacman` and the `pacman-dsa` folder is inside it:

```bash
cd /d/Downloads/pacman/pacman-dsa
```

Adjust the path if you extracted the project somewhere else.

### 3. Compile and launch the GUI

```bash
make pacman-gui
./pacman-gui.exe
```

The first command compiles the graphical game. The second launches it.

If `make` cannot find raylib, check that the UCRT64 raylib package is installed and that `pkg-config --modversion raylib` returns a version.

## Optional: build the terminal version

The original terminal frontend is also included:

```bash
make pacman
./pacman
```

The Makefile also includes these targets:

```bash
make test
make bench
```

## Requirements

- C++17-compatible compiler
- GNU Make
- raylib and `pkg-config` for the graphical version
- Windows build instructions above use MSYS2 UCRT64

## Notes

- The executable is generated locally when you build the project; it does not need to be committed to GitHub.
- The project uses a randomly generated maze, so layouts and ghost starting positions can vary between runs.
