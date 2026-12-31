//
// Created by roksa on 2026-12-28.
//

#ifndef SPACEPIRATE_MENUINTERFACE_H
#define SPACEPIRATE_MENUINTERFACE_H

#include <nlohmann/json.hpp>
#include <string>

#include "GameEngine/GUI/Components/components.h"
#include "GameEngine/KeyBindings.h"

namespace Game::SpacePirate::Menu {
    enum class MenuAction {
        None,
        Settings,
        MainMenu,
        Play,
        Continue,
        Quit
    };

    class MenuInterface {
    public:
        virtual ~MenuInterface(void) = default;

    public:
        virtual MenuAction Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) = 0;

        virtual void Draw(void) const = 0;
    };
}


#endif //SPACEPIRATE_MENUINTERFACE_H
