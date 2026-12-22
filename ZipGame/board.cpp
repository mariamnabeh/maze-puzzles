#include "Board.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

Board::Board(int size)
    : size(size),
      numbers(size, vector<int>(size, 0)),
      wallRight(size, vector<bool>(size, false)),
      wallDown(size, vector<bool>(size, false)) {}

bool Board::isInside(Cell c) const {
    return c.row >= 0 && c.row < size && c.col >= 0 && c.col < size;
}

void Board::setNumber(Cell c, int value) {
    if (isInside(c)) {
        numbers[c.row][c.col] = value;
    }
}

int Board::getNumber(Cell c) const {
    if (isInside(c)) {
        return numbers[c.row][c.col];
    }
    return 0;
}

void Board::addWall(Cell a, Cell b) {
    if (!isInside(a) || !isInside(b)) return;
    if (abs(a.row - b.row) + abs(a.col - b.col) != 1) return;

    if (a.row == b.row) {
        wallRight[a.row][min(a.col, b.col)] = true;
    } else {
        wallDown[min(a.row, b.row)][a.col] = true;
    }
}

bool Board::hasWall(Cell a, Cell b) const {
    if (!isInside(a) || !isInside(b)) return false;
    if (abs(a.row - b.row) + abs(a.col - b.col) != 1) return false;

    if (a.row == b.row) {
        return wallRight[a.row][min(a.col, b.col)];
    }
    return wallDown[min(a.row, b.row)][a.col];
}

int Board::getSize() const {
    return size;
}

void Board::print() const {
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            if (numbers[r][c] == 0) {
                cout << " .";
            } else if (numbers[r][c] < 10) {
                cout << " " << numbers[r][c];
            } else {
                cout << numbers[r][c];
            }

            if (wallRight[r][c]) {
                cout << " |";
            } else {
                cout << "  ";
            }
        }
        cout << "\n";

        for (int c = 0; c < size; c++) {
            if (wallDown[r][c]) {
                cout << "--  ";
            } else {
                cout << "    ";
            }
        }
        cout << "\n";
    }
}