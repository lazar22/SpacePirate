//
// Created by roksa on 2026-12-22.
//
#include "engine.h"

#include <iostream>

#include "raymath.h"
#include "rlgl.h"

namespace GameEngine::SpacePirate {
    Engine::Engine(const Resolution res, const char *title) {
        SetConfigFlags(FLAG_MSAA_4X_HINT);

        InitWindow(res.width, res.height, title);

        if (!IsWindowReady()) {
            std::cerr << "Window not ready" << std::endl;
            exit(1);
        }

        SetTargetFPS(60);

        DisableCursor();

        rlSetClipPlanes(1.0, 1000000.0);
    }

    Engine::~Engine() {
        if (player) {
            delete player;
        }

        CloseWindow();
        PHYSFS_deinit();
    }

    void Engine::Run() {
        while (!WindowShouldClose()) {
            BeginDrawing();
            ClearBackground(BLACK);

            Draw();
            EndMode3D();
            DrawUI();

            if (IsKeyPressed(KEY_TAB)) {
                if (IsCursorHidden()) {
                    EnableCursor();
                } else {
                    DisableCursor();
                }
            }

#if defined(_DEBUG) || !defined(NDEBUG)
            if (player != nullptr) {
                player->Teleport(SolarSystem);
            }
#endif

            EndDrawing();
        }
    }

    bool Engine::loadAssets(char **argv) {
        SetLoadFileDataCallback(LoadFromDisk);
        SetLoadFileTextCallback(LoadTextFromDisk);

        if (!PHYSFS_init(argv[0]) || !PHYSFS_mount("assets.pak", nullptr, 1)) {
            std::cerr << "Failed to mount assets.pak" << std::endl;
            return true;
        }

        SetLoadFileDataCallback(LoadFromDisk);

        const auto shipOpt = LoadJsonFile("data/player/starter_ship.json");
        if (!shipOpt) {
            std::cerr << "Failed to load starter_ship.json" << std::endl;
            CloseWindow();
            exit(1);
        }

        player = new Game::SpacePirate::PlayerController({40000, 0, -1000}, *shipOpt, defaultKeyBindings);

        const auto milkywayOut = LoadJsonFile("data/CelestialObjects/Galaxys/milkyway.json");
        if (!milkywayOut) {
            std::cerr << "Failed to load milkyway.json" << std::endl;
            CloseWindow();
            exit(1);
        }

        SolarSystem.Load(*milkywayOut);

        return false;
    }

    void Engine::unloadAssets() {
    }

    void Engine::Draw() {
        player->Update(GetFrameTime());
        SolarSystem.Update(GetFrameTime());

        BeginMode3D(player->GetCamera());

        player->Draw();
        SolarSystem.Draw(player->GetCamera());

#if (DEBUG)
        DrawCircle3D({0.0f, 0.0f, 0.0f}, 3.0f, {1.0f, 0.0f, 0.0f}, 90.0f, YELLOW);
        DrawGrid(20, 1.0f);
#endif
    }

    void Engine::DrawUI() {
        DrawFPS(10, 10);
        player->DrawUI();
    }

    void Engine::DrawFPS(const int x, const int y) {
        DrawText(std::to_string(GetFPS()).c_str(), x, y, 20, GREEN);
    }
}
