#include "Snake.h"

#include "Config.h"

Snake::Snake(GridPos head, int length) {
    reset(head, length);
}

void Snake::reset(GridPos head, int length) {
    segments.clear();
    queuedTurns.clear();
    direction = Direction::Right;

    for (int i = 0; i < length; i++) {
        segments.push_back({head.x - i, head.y});
    }
}

void Snake::setDirection(Direction newDirection) {
    if (queuedTurns.size() >= maxQueuedTurns) return;

    const Direction last = queuedTurns.empty() ? direction : queuedTurns.back();
    if (newDirection == last || newDirection == opposite(last)) return;

    queuedTurns.push_back(newDirection);
}

GridPos Snake::getNextHead() const {
    const Direction next = queuedTurns.empty() ? direction : queuedTurns.front();
    const GridPos offset = toOffset(next);
    const GridPos head = segments.front();

    return {head.x + offset.x, head.y + offset.y};
}

void Snake::advance(bool grow) {
    const GridPos nextHead = getNextHead();

    if (!queuedTurns.empty()) {
        direction = queuedTurns.front();
        queuedTurns.pop_front();
    }

    segments.push_front(nextHead);

    if (!grow) {
        segments.pop_back();
    }
}

bool Snake::occupies(GridPos pos, bool ignoreTail) const {
    const std::size_t count = segments.size() - (ignoreTail ? 1 : 0);

    for (std::size_t i = 0; i < count; i++) {
        if (segments[i] == pos) return true;
    }

    return false;
}

void Snake::render(const Board& board) const {
    constexpr float segmentScale = 0.8f;
    constexpr float roundness = 0.2f;

    for (std::size_t i = 0; i < segments.size(); i++) {
        const Rectangle cell = board.getCellRect(segments[i]);
        const float width = cell.width * segmentScale;
        const float height = cell.height * segmentScale;

        const Rectangle rect = {
            cell.x + (cell.width - width) / 2.0f,
            cell.y + (cell.height - height) / 2.0f,
            width,
            height
        };

        DrawRectangleRounded(rect, roundness, 0, i == 0 ? colors::snakeHead : colors::snakeBody);
    }
}
