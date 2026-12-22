#include "Game.h"
#include <iostream>
using namespace std;


Game::Game(Board b)
    : board(b), path(b.size), nextNumber(2), lastNumber(1) {
    for (int r = 0; r < board.size; r++) {
        for (int c = 0; c < board.size; c++) {
            int n = board.getNumber({r, c});
            if (n == 1) {
                path.push({r, c});
            }
            if (n > lastNumber) {
                lastNumber = n;
            }
        }
    }
}

bool Game::move(char direction) {
Cell now = path.top();
Cell next = now;

if (direction == 'w') next.row--;
else if (direction == 's') next.row++;
else if (direction == 'a') next.col--;
else if (direction == 'd') next.col++;
else return false;
if (!board.isInside(next)) return false;
if (board.hasWall(now, next)) return false;
int n = board.getNumber(next);
if (n != 0 && n != nextNumber) return false;


path.push(next);
if (n != 0) nextNumber++;
return true;



}




void Game::undo() {
    if (path.length() <= 1) return;
    if (board.getNumber(path.top()) != 0) nextNumber--;
    path.undo();
}



bool Game::isWin() const {
    return path.length() == board.size * board.size
        && board.getNumber(path.top()) == lastNumber;
}

void Game::print() const {
    Cell now = path.top();

    for (int r = 0; r < board.size; r++) {
        for (int c = 0; c < board.size; c++) {
            int n = board.getNumber({r, c});

            if (r == now.row && c == now.col) {
                cout << " @";
            } else if (n != 0) {
                cout << (n < 10 ? " " : "") << n;
            } else if (path.isVisited({r, c})) {
                cout << " *";
            } else {
                cout << " .";
            }

            if (board.wallRight[r][c]) {
                cout << " |";
            } else {
                cout << "  ";
            }
        }
        cout << "\n";

        for (int c = 0; c < board.size; c++) {
            if (board.wallDown[r][c]) {
                cout << "--  ";
            } else {
                cout << "    ";
            }
        }
        cout << "\n";
    }
}