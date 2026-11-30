#ifndef SNAKE_GAME_BOARD_H
#define SNAKE_GAME_BOARD_H

#include "raylib.h"
#include "Types.h"

class Board {
public:
    Board(int cols, int rows, float cellSize);

    int getCols() const { return cols; }
    int getRows() const { return rows; }

    bool contains(GridPos pos) const;

    Rectangle getBounds() const;
    Rectangle getCellRect(GridPos pos) const;

    void render() const;

private:
    int cols;
    int rows;
    float cellSize;
};

#endif //SNAKE_GAME_BOARD_H
