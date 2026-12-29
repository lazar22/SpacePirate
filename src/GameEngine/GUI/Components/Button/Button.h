//
// Created by roksa on 2026-12-28.
//

#ifndef SPACEPIRATE_BUTTON_H
#define SPACEPIRATE_BUTTON_H
#include <string>

#include "raylib.h"

#include "GameEngine/KeyBindings.h"

namespace GameEngine::SpacePirate::GUI::Components::Button {
    struct ButtonStyle {
        const Texture2D *texture{nullptr};
        const Sound *clickSound{nullptr};
    };

    class Button {
    public:
        Button(const Rectangle bounds, const std::string &text, const ButtonStyle style = {})
            : m_bounds(bounds), m_text(text), m_style(style) {
        }

        bool Update(const KeyBindings &key_bindings);

        void Draw(void) const;

        bool IsHovered(void) const { return m_hover; }

    private:
        ButtonStyle m_style;

        Rectangle m_bounds;
        std::string m_text;

        bool m_hover{false};
        bool m_pressed{false};
    };
}

#endif //SPACEPIRATE_BUTTON_H
