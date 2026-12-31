//
// Created by roksa on 2026-12-28.
//

#ifndef SPACEPIRATE_MAINMENU_H
#define SPACEPIRATE_MAINMENU_H

#include "Game/Menus/MenuInterface.h"

#include <optional>

namespace Game::SpacePirate::Menu {
    struct LabelInfo {
        std::string text;
        float x;
        float y;
        float font;
        Color color;
    };

    class MainMenu : public MenuInterface {
    public:
        explicit MainMenu(const nlohmann::json &config);

        ~MainMenu(void) override = default;

    public:
        void Draw(void) const override;

        MenuAction Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) override;

    private:
        void Build(void);

    private:
        using Button = GameEngine::SpacePirate::GUI::Components::Button::Button;
        using Slider = GameEngine::SpacePirate::GUI::Components::Slider::Slider;

        struct Entry {
            std::string id;
            Button button;
        };

        std::vector<Entry> m_buttons;

        nlohmann::json m_config;
        int m_width{0};
        std::optional<LabelInfo> label;

        std::string m_btnTexturePath;
        std::string m_btnSoundPath;

        bool m_canContinue{false};
    };
}

#endif //SPACEPIRATE_MAINMENU_H
