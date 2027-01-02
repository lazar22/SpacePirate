#ifndef SPACEPIRATE_STATIONMENU_H
#define SPACEPIRATE_STATIONMENU_H

#include <string>
#include <unordered_map>
#include <vector>
#include <nlohmann/json.hpp>
#include "raylib.h"
#include "GameEngine/KeyBindings.h"
#include "GameEngine/GUI/Components/components.h"

namespace Game::SpacePirate {
    class StationMenu {
    public:
        explicit StationMenu(const nlohmann::json &catalog) : m_catalog(catalog) {
        }

        ~StationMenu(void);

        StationMenu(const StationMenu &) = delete;

        StationMenu &operator=(const StationMenu &) = delete;

        // Returns true on the frame an upgrade is bought
        bool Update(bool inRange, nlohmann::json &upgrades, int &credits,
                    const GameEngine::SpacePirate::KeyBindings &keys);

        void Draw(const nlohmann::json &upgrades, int credits,
                  const GameEngine::SpacePirate::KeyBindings &bindings) const;

        bool IsOpen(void) const { return m_screen != Screen::None; }

    private:
        enum class Screen { None, Upgrade, Dialog };

        void Open(Screen screen);

        void Close(void);

        void Build(const nlohmann::json &upgrades, int credits);

        Texture2D Icon(const std::string &path);

        nlohmann::json m_catalog;

        std::unordered_map<std::string, Texture2D> m_icons;

        Screen m_screen = Screen::None;

        std::string m_message;
        std::vector<GameEngine::SpacePirate::GUI::Components::Button::Button> m_buttons;

        int m_width = 0;
        int m_height = 0;
        float m_scroll = 0.0f;

        bool m_inRange = false;
        bool m_restoreLock = false;
    };
}

#endif
