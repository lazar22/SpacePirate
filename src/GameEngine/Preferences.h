//
// Created by roksa on 2026-12-30.
//

#ifndef SPACEPIRATE_PREFERENCES_H
#define SPACEPIRATE_PREFERENCES_H

#include "KeyBindings.h"

namespace GameEngine::SpacePirate::Preferences {
    struct Data {
        int windowWidth{1280};
        int windowHeight{720};
        int windowFPSLock{60};

        bool fullscreen{false};
        bool vsync{false};
        bool msaa{true};

        float volume{1.0f};
        KeyBindings keyBindings;
    };

    Data LoadOrCreate(void);

    bool Save(const Data &data);
}

#endif //SPACEPIRATE_PREFERENCES_H
