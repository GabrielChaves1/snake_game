#include "raylib.h"

#include "Config.h"
#include "Game.h"

int main() {
    InitWindow(config::screenWidth, config::screenHeight, config::windowTitle);
    SetTargetFPS(config::targetFps);

    Game game;
    game.run();

    CloseWindow();
    return 0;
}
