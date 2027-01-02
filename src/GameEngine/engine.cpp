//
// Created by roksa on 2026-12-22.
//
#include "engine.h"

#include <iostream>

#include "GameEngine/GUI/Theme/Theme.h"

#include "raymath.h"
#include "rlgl.h"
#include "Game/Menus/MainMenu/mainmenu.h"
#include "Game/Menus/SettingsMenu/settingsmenu.h"
#include "JSONReader/JsonReader.h"

namespace GameEngine::SpacePirate {
    Engine::Engine(const Preferences::Data &pref, const char *title)
        : defaultKeyBindings(pref.keyBindings) {
        unsigned int flags{0};

        if (pref.msaa) flags |= FLAG_MSAA_4X_HINT;
        if (pref.vsync) flags |= FLAG_VSYNC_HINT;
        if (pref.fullscreen) flags |= FLAG_FULLSCREEN_MODE;
        SetConfigFlags(flags);

        InitWindow(pref.windowWidth, pref.windowHeight, title);

        if (!IsWindowReady()) {
            std::cerr << "Window not ready" << std::endl;
            exit(1);
        }

        SetExitKey(KEY_NULL); // Esc closes menus, not the game
        InitAudioDevice();
        SetMasterVolume(pref.volume);
        SetTargetFPS(pref.windowFPSLock);

        rlSetClipPlanes(1.0, 1000000.0);
    }

    Engine::~Engine() {
        if (player) {
            delete player;
        }

        // Free GPU resources before the window closes
        m_station.reset();
        m_stationMenu.reset();
        SolarSystem.Unload();
        m_menu.clear();

        CloseAudioDevice();
        CloseWindow();
        PHYSFS_deinit();
    }

    void Engine::Run() {
        while (m_running && !WindowShouldClose()) {
            if (m_state == GameState::MainMenu || m_state == GameState::SettingsMenu) {
                using Game::SpacePirate::Menu::MenuAction;
                switch (m_menu.at(m_state)->Update(defaultKeyBindings)) {
                    case MenuAction::Play:
                        if (NewGame()) StartLoading();
                        break;
                    case MenuAction::Continue:
                        if (ContinueGame()) StartLoading();
                        break;
                    case MenuAction::Settings:
                        TraceLog(LOG_INFO, "Opening Settings");
                        m_state = GameState::SettingsMenu;
                        break;
                    case MenuAction::MainMenu:
                        TraceLog(LOG_INFO, "Opening MainMenu");
                        m_state = GameState::MainMenu;
                        break;
                    case MenuAction::Quit: m_running = false;
                        break;
                    case MenuAction::None: break;
                }
            }

            BeginDrawing();
            ClearBackground(BLACK);

            switch (m_state) {
                case GameState::MainMenu:
                    m_menu[GameState::MainMenu]->Draw();
                    break;
                case GameState::SettingsMenu:
                    m_menu[GameState::SettingsMenu]->Draw();
                    break;
                case GameState::Loading:
                    DrawLoading();
                    break;
                case GameState::Playing:
                    DrawGame();
            }

            EndDrawing();

            if (m_state == GameState::Loading) RunNextLoadingTask();
        }

        SaveGame();
    }

    bool Engine::loadAssets(char **argv) {
        if (!PHYSFS_init(argv[0]) || !PHYSFS_mount("assets.pak", nullptr, 1)) {
            std::cerr << "Failed to mount assets.pak" << std::endl;
            return false;
        }

        SetLoadFileDataCallback(LoadFromDisk);
        SetLoadFileTextCallback(LoadTextFromDisk);

        GUI::Theme::Load("data/GUI/theme.json");

        InitMenus();

        return true;
    }

    void Engine::Draw() {
        const float dt = std::min(GetFrameTime(), 0.05f);

        m_station->Update(SolarSystem);
        const bool nearStation = m_station->InRange(player->GetPosition());
        player->SetNearStation(nearStation);
        player->SetCarry(m_station->Delta());

        if (m_stationMenu->Update(nearStation, player->Upgrades(), m_credits, defaultKeyBindings)) {
            player->ApplyUpgrades(m_upgradeCatalog, true);
        }

        // The game is paused while a station menu is open
        if (!m_stationMenu->IsOpen()) {
            SolarSystem.Update(dt);
            player->Update(dt, SolarSystem);
        }

        BeginMode3D(player->GetCamera());

        player->Draw();
        m_station->Draw();
        SolarSystem.Draw(player->GetCamera());
        player->DrawShield();

#if (DEBUG)
        DrawCircle3D({0.0f, 0.0f, 0.0f}, 3.0f, {1.0f, 0.0f, 0.0f}, 90.0f, YELLOW);
        DrawGrid(20, 1.0f);
#endif
    }

    void Engine::DrawUI() {
        DrawFPS(10, 10);
        player->DrawUI();
        m_stationMenu->Draw(player->Upgrades(), m_credits, defaultKeyBindings);
    }

    void Engine::DrawFPS(const int x, const int y) {
        DrawText(std::to_string(GetFPS()).c_str(), x, y, 20, GREEN);
    }

    void Engine::StartLoading() {
        m_state = GameState::Loading;

        m_tasks.push_back({
            "Ship", [this] {
                const std::string id = m_save.data.value("active_ship", "starter_ship");
                auto ship = LoadJsonFile(("data/player/" + id + ".json").c_str());
                const auto catalog = LoadJsonFile("data/player/upgrades.json");
                if (!ship || !catalog) {
                    TraceLog(LOG_ERROR, "Failed to load ship or upgrades");
                    return false;
                }

                ship->merge_patch(m_save.data.value("ships", nlohmann::json::object())
                    .value(id, nlohmann::json::object()));

                const auto p = m_save.data.at("player").at("position");
                const Vector3 spawnPos = {p.at(0).get<float>(), p.at(1).get<float>(), p.at(2).get<float>()};
                player = new Game::SpacePirate::PlayerController(spawnPos, *ship, defaultKeyBindings);

                m_upgradeCatalog = *catalog;
                player->ApplyUpgrades(m_upgradeCatalog);
                m_stationMenu = std::make_unique<Game::SpacePirate::StationMenu>(m_upgradeCatalog);
                m_credits = m_save.data.at("player").value("credits", 5000);
                return true;
            }
        });

        const auto system = LoadJsonFile("data/CelestialObjects/Galaxys/milkyway.json");
        if (!system) {
            m_running = false;
            std::cerr << "Failed to load solar system" << std::endl;
            return;
        }

        m_tasks.push_back({
            "Star and Shaders", [this, data = *system] {
                return SolarSystem.BeginLoad(data);
            }
        });

        for (const auto &entry: system->at("planets_positions")) {
            m_tasks.push_back({
                entry.at("id").get<std::string>(),
                [this, entry] { return SolarSystem.LoadBody(entry); }
            });
        }

        m_tasks.push_back({
            "Space Station", [this, data = *system] {
                m_station = std::make_unique<Game::SpacePirate::SpaceStation>();
                m_station->Load(data.value("space_station", nlohmann::json::object()));
                return true;
            }
        });
    }


    void Engine::RunNextLoadingTask() {
        if (m_nextTask >= m_tasks.size()) {
            return;
        }

        if (!m_tasks[m_nextTask].run()) {
            std::cerr << "Failed to load: " << m_tasks[m_nextTask].label << std::endl;
            m_running = false;
            return;
        }

        if (++m_nextTask == m_tasks.size()) {
            m_state = GameState::Playing;
            DisableCursor();
        }
    }

    void Engine::DrawLoading() {
        if (m_nextTask >= m_tasks.size()) {
            return;
        }

        const int width = 400;
        const int x = (GetScreenWidth() - width) / 2;
        const int y = GetScreenHeight() / 2;
        const float progress = static_cast<float>(m_nextTask) / m_tasks.size();

        DrawText(TextFormat("Loading %s...", m_tasks[m_nextTask].label.c_str()), x, y - 30, 20, WHITE);
        DrawRectangle(x, y, static_cast<int>(width * progress), 20, SKYBLUE);
        DrawRectangleLines(x, y, width, 20, WHITE);
    }

    void Engine::DrawGame() {
        Draw();
        EndMode3D();

        if (player != nullptr) {
            SolarSystem.DrawMarkers(player->GetCamera(), player->GetPosition());
        }

        DrawUI();
        
#if defined(_DEBUG) || !defined(NDEBUG)
        if (player != nullptr) {
            player->Teleport(SolarSystem);
        }
#endif
    }

    void Engine::InitMenus() {
        TraceLog(LOG_INFO, "Engine: Loading Menus");
        const auto mainMenuConfig = LoadJsonFile("data/GUI/mainmenu.json");
        m_menu[GameState::MainMenu] =
                std::make_unique<Game::SpacePirate::Menu::MainMenu>(mainMenuConfig.value_or(nlohmann::json::object()));

        const auto settingsMenuConfig = LoadJsonFile("data/GUI/settingsmenu.json");
        m_menu[GameState::SettingsMenu] =
                std::make_unique<Game::SpacePirate::Menu::SettingsMenu>(
                    settingsMenuConfig.value_or(nlohmann::json::object()));

        for (auto &entry: m_menu) {
            if (entry.second == nullptr) {
                TraceLog(LOG_ERROR, "InitMenus: Failed to create menu");
            }
        }
    }

    bool Engine::NewGame() {
        // "ships" holds only what changes during play, so edits to the ship files still apply
        const nlohmann::json data = {
            {"active_ship", "starter_ship"},
            {"ships", nlohmann::json::object()},
            {"player", {{"position", {40000.0f, 0.0f, -1000.0f}}, {"credits", 5000}}}
        };

        auto slot = SaveSystem::CreateNew(data);
        if (!slot) {
            TraceLog(LOG_ERROR, "Failed to create new save");
            return false;
        }

        m_save = std::move(*slot);
        return true;
    }

    bool Engine::ContinueGame() {
        auto slot = SaveSystem::LoadLatest();
        if (!slot) {
            TraceLog(LOG_ERROR, "Failed to load save");
            return false;
        }

        m_save = std::move(*slot);
        return true;
    }

    void Engine::SaveGame() {
        if (!player || m_state != GameState::Playing) return;

        const std::string id = m_save.data.value("active_ship", "starter_ship");
        player->WriteState(m_save.data["ships"][id]);

        const Vector3 p = player->GetPosition();
        m_save.data["player"]["position"] = {p.x, p.y, p.z};
        m_save.data["player"]["credits"] = m_credits;

        SaveSystem::Write(m_save.path, m_save.data);
    }
}
