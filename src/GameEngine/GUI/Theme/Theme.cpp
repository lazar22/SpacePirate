//
// Created by roksa on 2026-12-30.
//

#include "Theme.h"

#include <iostream>

#include "GameEngine/JSONReader/JsonReader.h"

namespace GameEngine::SpacePirate::GUI::Theme {
    static Data s_theme;

    static void ReadColor(const nlohmann::json &json, const char *key, Color &out) {
        if (!json.contains(key)) {
            return;
        }

        const auto &color = json[key];
        out = {color.at(0), color.at(1), color.at(2), 255};
    }

    void Load(const char *path) {
        const auto json = LoadJsonFile(path);
        if (!json) {
            std::cerr << "Failed to load theme: " << path << std::endl;
            return;
        }

        ReadColor(*json, "text", s_theme.text);
        ReadColor(*json, "surface", s_theme.surface);
        ReadColor(*json, "accent", s_theme.accent);
        ReadColor(*json, "button_text", s_theme.buttonText);
        ReadColor(*json, "panel_text", s_theme.panelText);
        ReadColor(*json, "pip_empty", s_theme.pipEmpty);
        ReadColor(*json, "pip_outline", s_theme.pipOutline);
        ReadColor(*json, "overlay", s_theme.overlay);
        ReadColor(*json, "prompt_background", s_theme.promptBackground);
        ReadColor(*json, "prompt_text", s_theme.promptText);
        
        s_theme.fontSize = json->value("font_size", s_theme.fontSize);
    }

    const Data &Get() { return s_theme; }
}
