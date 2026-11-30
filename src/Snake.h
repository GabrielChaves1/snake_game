#ifndef SNAKE_GAME_SNAKE_H
#define SNAKE_GAME_SNAKE_H

#include <cstddef>
#include <deque>

#include "Board.h"
#include "Types.h"

class Snake {
public:
    Snake(GridPos head, int length);

    void reset(GridPos head, int length);

    void setDirection(Direction direction);

    GridPos getNextHead() const;

    void advance(bool grow);

    bool occupies(GridPos pos, bool ignoreTail = false) const;

    std::size_t getLength() const { return segments.size(); }

    void render(const Board& board) const;

private:
    static constexpr std::size_t maxQueuedTurns = 2;

    std::deque<GridPos> segments;
    Direction direction = Direction::Right;
    std::deque<Direction> queuedTurns;
};

#endif //SNAKE_GAME_SNAKE_H
