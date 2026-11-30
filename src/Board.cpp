#include "Board.h"

#include "Config.h"

namespace {
    constexpr float frameThickness = 4.0f;
    constexpr float gridThickness = 1.0f;
}

Board::Board(int cols, int rows, float cellSize)
    : cols(cols), rows(rows), cellSize(cellSize) {
}

bool Board::contains(GridPos pos) const {
    return pos.x >= 0 && pos.x < cols &&
           pos.y >= 0 && pos.y < rows;
}

Rectangle Board::getBounds() const {
    const float width = static_cast<float>(cols) * cellSize;
    const float height = static_cast<float>(rows) * cellSize;

    return {
        (static_cast<float>(GetScreenWidth()) - width) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - height) / 2.0f,
        width,
        height
    };
}

Rectangle Board::getCellRect(GridPos pos) const {
    const Rectangle bounds = getBounds();

    return {
        bounds.x + static_cast<float>(pos.x) * cellSize,
        bounds.y + static_cast<float>(pos.y) * cellSize,
        cellSize,
        cellSize
    };
}

void Board::render() const {
    const Rectangle bounds = getBounds();

    for (int col = 1; col < cols; col++) {
        const float x = bounds.x + static_cast<float>(col) * cellSize;
        DrawLineEx({x, bounds.y}, {x, bounds.y + bounds.height}, gridThickness, colors::grid);
    }

    for (int row = 1; row < rows; row++) {
        const float y = bounds.y + static_cast<float>(row) * cellSize;
        DrawLineEx({bounds.x, y}, {bounds.x + bounds.width, y}, gridThickness, colors::grid);
    }

    const Rectangle frame = {
        bounds.x - frameThickness,
        bounds.y - frameThickness,
        bounds.width + frameThickness * 2.0f,
        bounds.height + frameThickness * 2.0f
    };
    DrawRectangleLinesEx(frame, frameThickness, colors::frame);
}
