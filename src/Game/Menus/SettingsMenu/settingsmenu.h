//
// Created by roksa on 2026-12-30.
//

#ifndef SPACEPIRATE_SETTINGSMENU_H
#define SPACEPIRATE_SETTINGSMENU_H

#include "Game/Menus/MenuInterface.h"
#include "GameEngine/GUI/Components/components.h"

namespace Game::SpacePirate::Menu {
    class SettingsMenu : public MenuInterface {
    public:
        explicit SettingsMenu(const nlohmann::json &config);

        MenuAction Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) override;

        void Draw(void) const override;

    private:
        using Button = GameEngine::SpacePirate::GUI::Components::Button::Button;

        struct Entry {
            std::string id;
            Button button;
        };

        std::vector<Entry> m_buttons;
    };
}

#endif //SPACEPIRATE_SETTINGSMENU_H
