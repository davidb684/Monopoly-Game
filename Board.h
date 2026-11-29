#ifndef BOARD_H
#define BOARD_H

#include <string>
#include "Space.h"

using namespace std;

class Board
{
    private:
        Space spaces[40];
    public:
        Board();

        Space getSpace(int index);
};

#endif