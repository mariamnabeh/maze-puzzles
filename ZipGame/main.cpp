#include <iostream>
#include "Game.h"
#include "Generator.h"
using namespace std;

int main() {
    int level = 1;

    while (true) {
        Board b = generateLevel(5, 5);
        Game game(b);
        char key;

        cout << "\n=== Level " << level << " ===\n";

        while (!game.isWin()) {
            game.print();
            cout << "w/a/s/d move, u undo, q quit: ";
            cin >> key;

            if (!cin || key == 'q') return 0;

            if (key == 'u') {
                game.undo();
            } else if (!game.move(key)) {
                cout << "Invalid move!\n";
            }
        }

        game.print();
        cout << "You win! Next level...\n";
        level++;
    }
}