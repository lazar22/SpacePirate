//
// Created by roksa on 2026-12-30.
//

#ifndef SPACEPIRATE_THEME_H
#define SPACEPIRATE_THEME_H
#include "raylib.h"

namespace GameEngine::SpacePirate::GUI::Theme {
    struct Data {
        Color text{WHITE};
        Color surface{WHITE};
        Color accent{SKYBLUE};
        Color buttonText{BLACK};
        int fontSize{20};
    };

    void Load(const char *path);

    const Data &Get(void);
}

#endif //SPACEPIRATE_THEME_H
