//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_KEYBINDINGS_H
#define SPACEPIRATE_KEYBINDINGS_H

#include "raylib.h"

namespace GameEngine::SpacePirate {
    struct KeyBindings {
        int forwardKey{KEY_W};
        int backwardKey{KEY_S};
        int leftKey{KEY_A};
        int rightKey{KEY_D};
    };
}

#endif //SPACEPIRATE_KEYBINDINGS_H
