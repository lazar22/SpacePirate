#include <iostream>
#include "raylib.h"
#include "raymath.h"

#include <Game/Player/PlayerController.h>
#include <GameEngine/KeyBindings.h>

int main() {
    InitWindow(600, 600, "Hello World");

    if (!IsWindowReady()) {
        std::cerr << "Window not ready" << std::endl;
        return 1;
    }

    const GameEngine::SpacePirate::KeyBindings defaultKeyBindings;
    Game::SpacePirate::PlayerController player({0, 1, 0}, defaultKeyBindings);

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        player.Update(GetFrameTime());

        BeginMode3D(player.GetCamera());

        player.Draw();
        DrawCircle3D({0.0f, 0.0f, 0.0f}, 3.0f, {1.0f, 0.0f, 0.0f}, 90.0f, YELLOW);
        DrawGrid(20, 1.0f);

        EndMode3D();
        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
