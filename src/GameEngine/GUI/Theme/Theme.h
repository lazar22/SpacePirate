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
        Color panelText{25, 25, 25, 255};
        Color pipEmpty{255, 255, 255, 255};
        Color pipOutline{80, 80, 80, 255};
        Color overlay{0, 0, 0, 255};
        Color promptBackground{0, 0, 0, 255};
        Color promptText{245, 245, 245, 255};
        
        int fontSize{20};
    };

    void Load(const char *path);

    const Data &Get(void);
}

#endif //SPACEPIRATE_THEME_H
