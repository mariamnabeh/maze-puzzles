#include <iostream>
#include "Game.h"
using namespace std;

int main() {
    Board b(3);
    b.setNumber({0, 0}, 1);
    b.setNumber({1, 2}, 2);
    b.setNumber({2, 2}, 3);
    b.addWall({0, 0}, {1, 0});

    Game game(b);
    char key;

    while (!game.isWin()) {
        game.print();
        cout << "w/a/s/d move, u undo, q quit: ";
        cin >> key;

        if (!cin || key == 'q') return 0;
        if (key == 'u') game.undo();
        else if (!game.move(key)) cout << "Invalid move!\n";
    }

    game.print();
    cout << "You win!\n";
}