//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_KEYBINDINGS_H
#define SPACEPIRATE_KEYBINDINGS_H

#include "raylib.h"

namespace GameEngine::SpacePirate {
    inline constexpr int MOUSE_OFFSET = 1000;
    constexpr int Mouse(const int button) { return MOUSE_OFFSET + button; }

    struct KeyBindings {
        int forwardKey{KEY_W};
        int backwardKey{KEY_S};
        int leftKey{KEY_A};
        int rightKey{KEY_D};
        int boostKey{KEY_LEFT_SHIFT};
        int mouseLockKey{KEY_TAB};
        int slingshotLockKey{KEY_F};
        int fireKey{MOUSE_BUTTON_LEFT};

        // GUI
        int interactKey{MOUSE_BUTTON_LEFT};
        int upgradeStore{KEY_F};
        int shipStore{KEY_E};
        int stationGuild{KEY_Q};
        int exit{KEY_ESCAPE};
    };

    struct KeyEntry {
        const char *name;
        int KeyBindings::*member;
    };

    inline constexpr KeyEntry KEY_TABLE[] = {
        {"forward", &KeyBindings::forwardKey},
        {"backward", &KeyBindings::backwardKey},
        {"left", &KeyBindings::leftKey},
        {"right", &KeyBindings::rightKey},
        {"boost", &KeyBindings::boostKey},
        {"toggleMouse", &KeyBindings::mouseLockKey},
        {"toggleSlingshot", &KeyBindings::slingshotLockKey},
        {"fire", &KeyBindings::fireKey},
        {"interact", &KeyBindings::interactKey},
        {"stationUpgradeStore", &KeyBindings::upgradeStore},
        {"stationShipStore", &KeyBindings::shipStore},
        {"stationGuild", &KeyBindings::stationGuild},
        {"exit", &KeyBindings::exit},
    };

    inline bool IsBindingDown(const int b) {
        return b >= MOUSE_OFFSET ? IsMouseButtonDown(b - MOUSE_OFFSET) : IsKeyDown(b);
    }

    inline bool IsBindingPressed(const int b) {
        return b >= MOUSE_OFFSET ? IsMouseButtonPressed(b - MOUSE_OFFSET) : IsKeyPressed(b);
    }

    inline bool IsBindingReleased(const int b) {
        return b >= MOUSE_OFFSET ? IsMouseButtonReleased(b - MOUSE_OFFSET) : IsKeyReleased(b);
    }
}

#endif //SPACEPIRATE_KEYBINDINGS_H
