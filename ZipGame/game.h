#pragma once

#include "Board.h"
#include "Path.h"
using namespace std;

class Game {
public:
    Board board;
    Path path;
    int nextNumber;  
    int lastNumber;   

    Game(Board b);
    bool move(char direction);
    void undo();
    bool isWin() const;
    void print() const;
};