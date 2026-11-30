#ifndef SNAKE_GAME_CONFIG_H
#define SNAKE_GAME_CONFIG_H

#include "raylib.h"
#include "Types.h"

namespace config {
    inline constexpr int screenWidth = 800;
    inline constexpr int screenHeight = 800;
    inline constexpr int targetFps = 60;
    inline constexpr char windowTitle[] = "Snake Game";

    inline constexpr int boardCols = 20;
    inline constexpr int boardRows = 20;
    inline constexpr float cellSize = 30.0f;

    inline constexpr GridPos snakeStartHead = {6, boardRows / 2};
    inline constexpr int snakeStartLength = 5;

    inline constexpr float startMoveInterval = 0.20f;
    inline constexpr float minMoveInterval = 0.07f;
    inline constexpr float moveIntervalStep = 0.004f;
}

namespace colors {
    inline constexpr Color background = {0xAC, 0xC9, 0x63, 0xFF};
    inline constexpr Color frame = {0x27, 0x37, 0x18, 0xFF};
    inline constexpr Color grid = {0x9C, 0xB6, 0x56, 0xFF};
    inline constexpr Color snakeHead = {0x27, 0x37, 0x18, 0xFF};
    inline constexpr Color snakeBody = {0x40, 0x57, 0x2A, 0xFF};
    inline constexpr Color food = {0xB0, 0x3A, 0x2E, 0xFF};
    inline constexpr Color text = {0x27, 0x37, 0x18, 0xFF};
    inline constexpr Color overlay = {0xAC, 0xC9, 0x63, 0xCC};
}

#endif //SNAKE_GAME_CONFIG_H
