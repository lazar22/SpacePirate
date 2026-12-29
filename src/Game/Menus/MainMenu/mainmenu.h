//
// Created by roksa on 2026-12-28.
//

#ifndef SPACEPIRATE_MAINMENU_H
#define SPACEPIRATE_MAINMENU_H

#include "Game/Menus/MenuInterface.h"

namespace Game::SpacePirate::Menu {
    using Button = GameEngine::SpacePirate::GUI::Components::Button::Button;

    struct Entry {
        std::string id;
        Button button;
    };

    struct LabelInfo {
        std::string text;
        float x;
        float y;
        float font;
        Color color;
    };

    class MainMenu : public MenuInterface {
    public:
        MainMenu(const nlohmann::json &config);

        ~MainMenu(void) override = default;

    public:
        void Draw(void) const override;

        MenuAction Update(void) override;

    private:
        std::vector<Entry> m_buttons;

        LabelInfo *label{nullptr};

        std::string m_btnTexturePath;
        std::string m_btnSoundPath;
    };
}

#endif //SPACEPIRATE_MAINMENU_H
