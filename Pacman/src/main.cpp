
#include <cstdlib>
#include <cstring>
#include "Game.h"

int main(int argc, char** argv) {
    unsigned seed = randomSeed();
    for (int i = 1; i < argc; ++i)
        if (!std::strcmp(argv[i], "--seed") && i + 1 < argc) seed = (unsigned)std::atoi(argv[++i]);
    Terminal term;
    Game game(seed);
    game.run(term);
    return 0;
}
