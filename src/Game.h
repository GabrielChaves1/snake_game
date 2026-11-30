#ifndef SNAKE_GAME_GAME_H
#define SNAKE_GAME_GAME_H

#include "Board.h"
#include "Food.h"
#include "Snake.h"

class Game {
public:
    Game();

    void run();

private:
    enum class State { Playing, Paused, GameOver, Won };

    void reset();
    void handleInput();
    void update(float dt);
    void step();
    float getMoveInterval() const;

    void render() const;
    void renderHud() const;
    void renderOverlay(const char* title, const char* subtitle) const;

    Board board;
    Snake snake;
    Food food;

    State state = State::Playing;
    int score = 0;
    int bestScore = 0;
    float moveTimer = 0.0f;
};

#endif //SNAKE_GAME_GAME_H
