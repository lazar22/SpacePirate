//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_ENGINE_H
#define SPACEPIRATE_ENGINE_H

#include "KeyBindings.h"
#include "Preferences.h"
#include "Game/Menus/MenuInterface.h"
#include "Game/Menus/StationMenu/StationMenu.h"
#include "GameEngine/SaveSystem/SaveSystem.h"
#include "Game/Planets/SolarSystem/SolarSystemManager.h"
#include "Game/Player/PlayerController.h"
#include "Game/SpaceStation/SpaceStation.h"

namespace GameEngine::SpacePirate {
    struct Resolution {
        int width{1280};
        int height{720};
    };

    enum class GameState {
        MainMenu,
        SettingsMenu,
        Loading,
        Playing,
    };

    struct LoadTask {
        std::string label;
        std::function<bool()> run;
    };


    class Engine {
    public:
        Engine(const Preferences::Data &pref, const char *title);

        ~Engine(void);

        Engine(const Engine &) = delete;

        Engine &operator=(const Engine &) = delete;

        Engine(Engine &&) = delete;

        Engine &operator=(Engine &&) = delete;

        Engine(const Engine &&) = delete;

        Engine &operator=(const Engine &&) = delete;

    public:
        void Run(void);

        bool loadAssets(char **argv);

    private:
        void Draw(void);

        void DrawUI(void);

        void DrawFPS(int x, int y);

        void StartLoading(void);

        void RunNextLoadingTask(void);

        void DrawLoading(void);

        void DrawGame(void);

        void InitMenus(void);

        bool NewGame(void);

        bool ContinueGame(void);

        void SaveGame(void);

    private:
        GameState m_state{GameState::MainMenu};
        std::vector<LoadTask> m_tasks;

        SaveSystem::Slot m_save;

        size_t m_nextTask{0};
        
        bool m_running{true};
        bool showFPS{true};

        const KeyBindings defaultKeyBindings;
        Game::SpacePirate::PlayerController *player{nullptr};

        Game::SpacePirate::SolarSystemManager SolarSystem{};

        std::unordered_map<GameState, std::unique_ptr<Game::SpacePirate::Menu::MenuInterface> > m_menu;

        std::unique_ptr<Game::SpacePirate::SpaceStation> m_station;
        std::unique_ptr<Game::SpacePirate::StationMenu> m_stationMenu;
        nlohmann::json m_upgradeCatalog;

        int m_credits = 0;
    };
}

#endif //SPACEPIRATE_ENGINE_H
