#ifndef SNAKE_GAME_TYPES_H
#define SNAKE_GAME_TYPES_H

struct GridPos {
    int x = 0;
    int y = 0;

    friend bool operator==(const GridPos&, const GridPos&) = default;
};

enum class Direction { Up, Down, Left, Right };

constexpr GridPos toOffset(Direction direction) {
    switch (direction) {
        case Direction::Up:    return {0, -1};
        case Direction::Down:  return {0, 1};
        case Direction::Left:  return {-1, 0};
        case Direction::Right: return {1, 0};
    }
    return {0, 0};
}

constexpr Direction opposite(Direction direction) {
    switch (direction) {
        case Direction::Up:    return Direction::Down;
        case Direction::Down:  return Direction::Up;
        case Direction::Left:  return Direction::Right;
        case Direction::Right: return Direction::Left;
    }
    return direction;
}

#endif //SNAKE_GAME_TYPES_H
