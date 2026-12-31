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
        Button(const Rectangle bounds, const std::string &text, const ButtonStyle style = {}, const bool enabled = true)
            : m_bounds(bounds), m_text(text), m_style(style), m_enabled(enabled) {
        }

        bool Update(const KeyBindings &key_bindings);

        void Draw(void) const;

        bool IsHovered(void) const { return m_hover; }

        bool IsEnabled(void) const { return m_enabled; }

    private:
        ButtonStyle m_style;

        Rectangle m_bounds;
        std::string m_text;

        bool m_hover{false};
        bool m_pressed{false};
        bool m_enabled{true};
    };
}

#endif //SPACEPIRATE_BUTTON_H
