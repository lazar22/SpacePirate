//
// Created by roksa on 2026-12-28.
//

#ifndef SPACEPIRATE_MAINMENU_H
#define SPACEPIRATE_MAINMENU_H

#include "Game/Menus/MenuInterface.h"

namespace Game::SpacePirate::Menu {
    class MainMenu : public MenuInterface {
    public:
        MainMenu(void);

        ~MainMenu(void) override = default;

    public:
        void Draw(void) const override;

        MenuAction Update(void) override;

    private:
        using Button = GameEngine::SpacePirate::GUI::Components::Button::Button;

        Button m_play;
        Button m_quit;
    };
}

#endif //SPACEPIRATE_MAINMENU_H
