#include "Board.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;
//  board fun
Board::Board(int size)
: size (size),
  numbers(size, vector<int>(size, 0)),
      wallRight(size, vector<bool>(size, false)),
      wallDown(size, vector<bool>(size, false)) {}

// inside fun
bool Board::isInside(Cell c) const {
    return c.row >= 0 && c.row < size && c.col >= 0 && c.col < size;
}

// num is and return functions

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





