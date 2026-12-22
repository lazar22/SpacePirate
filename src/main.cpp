#include <iostream>
#include "raylib.h"
#include "raymath.h"

#include <Game/Player/PlayerController.h>

#include <GameEngine/JSONReader/JsonReader.h>
#include <GameEngine/KeyBindings.h>

static unsigned char *LoadFromDisk(const char *path, int *size) {
    *size = 0;
    if (path[0] == '.' && path[1] == '/') path += 2;

    PHYSFS_File *file = PHYSFS_openRead(path);
    TraceLog(LOG_INFO, "PAK: %s -> %s", path, file ? "found" : "NOT FOUND");
    if (!file) return nullptr;

    const PHYSFS_sint64 len = PHYSFS_fileLength(file);
    unsigned char *data = nullptr;
    if (len > 0) data = static_cast<unsigned char *>(MemAlloc(static_cast<unsigned int>(len)));
    if (data && PHYSFS_readBytes(file, data, len) == len) {
        *size = static_cast<int>(len);
    } else {
        MemFree(data);
        data = nullptr;
    }
    PHYSFS_close(file);
    return data;
}

int main(int argc, char **argv) {
    InitWindow(600, 600, "Hello World");

    if (!IsWindowReady()) {
        std::cerr << "Window not ready" << std::endl;
        return 1;
    }

    const GameEngine::SpacePirate::KeyBindings defaultKeyBindings;

    if (!PHYSFS_init(argv[0]) || !PHYSFS_mount("assets.pak", nullptr, 1)) {
        std::cerr << "Failed to mount assets.pak" << std::endl;
        return 1;
    }

    SetLoadFileDataCallback(LoadFromDisk);

    const auto shipOpt = GameEngine::SpacePirate::LoadJsonFile("data/player/starter_ship.json");
    if (!shipOpt) {
        std::cerr << "Failed to load starter_ship.json" << std::endl;
        CloseWindow();
        return 1;
    }

    Game::SpacePirate::PlayerController player(
        {0, 1, 0},
        *shipOpt,
        defaultKeyBindings);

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

    player.Unload();
    CloseWindow();

    return 0;
}
