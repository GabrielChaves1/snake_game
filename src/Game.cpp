#include "Game.h"

#include <algorithm>

#include "Config.h"

Game::Game()
    : board(config::boardCols, config::boardRows, config::cellSize),
      snake(config::snakeStartHead, config::snakeStartLength) {
    reset();
}

void Game::run() {
    while (!WindowShouldClose()) {
        handleInput();
        update(GetFrameTime());
        render();
    }
}

void Game::reset() {
    snake.reset(config::snakeStartHead, config::snakeStartLength);
    food.respawn(board, snake);

    score = 0;
    moveTimer = 0.0f;
    state = State::Playing;
}

void Game::handleInput() {
    switch (state) {
        case State::Playing:
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) snake.setDirection(Direction::Up);
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) snake.setDirection(Direction::Down);
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) snake.setDirection(Direction::Left);
            if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) snake.setDirection(Direction::Right);
            if (IsKeyPressed(KEY_P)) state = State::Paused;
            break;

        case State::Paused:
            if (IsKeyPressed(KEY_P)) state = State::Playing;
            break;

        case State::GameOver:
        case State::Won:
            if (IsKeyPressed(KEY_R)) reset();
            break;
    }
}

void Game::update(float dt) {
    if (state != State::Playing) return;

    moveTimer += dt;

    while (state == State::Playing && moveTimer >= getMoveInterval()) {
        moveTimer -= getMoveInterval();
        step();
    }
}

void Game::step() {
    const GridPos nextHead = snake.getNextHead();
    const bool eats = nextHead == food.getPosition();

    if (!board.contains(nextHead) || snake.occupies(nextHead, !eats)) {
        state = State::GameOver;
        return;
    }

    snake.advance(eats);

    if (eats) {
        score++;
        bestScore = std::max(bestScore, score);

        if (!food.respawn(board, snake)) {
            state = State::Won;
        }
    }
}

float Game::getMoveInterval() const {
    const float interval = config::startMoveInterval
                           - static_cast<float>(score) * config::moveIntervalStep;

    return std::max(config::minMoveInterval, interval);
}

void Game::render() const {
    BeginDrawing();
    ClearBackground(colors::background);

    board.render();

    if (state != State::Won) {
        food.render(board);
    }
    snake.render(board);

    renderHud();

    switch (state) {
        case State::Playing:
            break;
        case State::Paused:
            renderOverlay("PAUSED", "Press P to resume");
            break;
        case State::GameOver:
            renderOverlay("GAME OVER", "Press R to restart");
            break;
        case State::Won:
            renderOverlay("YOU WIN!", "Press R to play again");
            break;
    }

    EndDrawing();
}

void Game::renderHud() const {
    constexpr int fontSize = 28;
    constexpr int gap = 16;

    const Rectangle bounds = board.getBounds();
    const int y = static_cast<int>(bounds.y) - fontSize - gap;

    const char* scoreText = TextFormat("Score: %d", score);
    DrawText(scoreText, static_cast<int>(bounds.x), y, fontSize, colors::text);

    const char* bestText = TextFormat("Best: %d", bestScore);
    const int bestX = static_cast<int>(bounds.x + bounds.width) - MeasureText(bestText, fontSize);
    DrawText(bestText, bestX, y, fontSize, colors::text);
}

void Game::renderOverlay(const char* title, const char* subtitle) const {
    constexpr int titleSize = 48;
    constexpr int subtitleSize = 22;
    constexpr int spacing = 14;

    const Rectangle bounds = board.getBounds();
    DrawRectangleRec(bounds, colors::overlay);

    const int centerX = static_cast<int>(bounds.x + bounds.width / 2.0f);
    const int centerY = static_cast<int>(bounds.y + bounds.height / 2.0f);
    const int top = centerY - (titleSize + spacing + subtitleSize) / 2;

    DrawText(title, centerX - MeasureText(title, titleSize) / 2, top, titleSize, colors::text);
    DrawText(subtitle, centerX - MeasureText(subtitle, subtitleSize) / 2,
             top + titleSize + spacing, subtitleSize, colors::text);
}
