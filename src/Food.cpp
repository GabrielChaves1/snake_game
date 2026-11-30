#include "Food.h"

#include <vector>

#include "Config.h"

bool Food::respawn(const Board& board, const Snake& snake) {
    std::vector<GridPos> freeCells;

    for (int y = 0; y < board.getRows(); y++) {
        for (int x = 0; x < board.getCols(); x++) {
            const GridPos pos = {x, y};
            if (!snake.occupies(pos)) {
                freeCells.push_back(pos);
            }
        }
    }

    if (freeCells.empty()) return false;

    const int index = GetRandomValue(0, static_cast<int>(freeCells.size()) - 1);
    position = freeCells[static_cast<std::size_t>(index)];
    return true;
}

void Food::render(const Board& board) const {
    constexpr float radiusScale = 0.35f;

    const Rectangle cell = board.getCellRect(position);
    const Vector2 center = {
        cell.x + cell.width / 2.0f,
        cell.y + cell.height / 2.0f
    };

    DrawCircleV(center, cell.width * radiusScale, colors::food);
}
