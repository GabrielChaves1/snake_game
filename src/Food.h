#ifndef SNAKE_GAME_FOOD_H
#define SNAKE_GAME_FOOD_H

#include "Board.h"
#include "Snake.h"
#include "Types.h"

class Food {
public:
    GridPos getPosition() const { return position; }

    bool respawn(const Board& board, const Snake& snake);

    void render(const Board& board) const;

private:
    GridPos position;
};

#endif //SNAKE_GAME_FOOD_H
