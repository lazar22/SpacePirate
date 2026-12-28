//
// Created by roksa on 2026-12-28.
//

#ifndef SPACEPIRATE_BUTTON_H
#define SPACEPIRATE_BUTTON_H
#include <string>

#include "raylib.h"

#include "GameEngine/KeyBindings.h"

namespace GameEngine::SpacePirate::GUI::Components::Button {
    class Button {
    public:
        Button(const Rectangle bounds, const std::string &text) : m_bounds(bounds), m_text(text) {
        }

        bool Update(void);

        void Draw(void) const;

        bool IsHovered(void) const { return m_hover; }

    private:
        Rectangle m_bounds;
        std::string m_text;

        bool m_hover{false};
        bool m_pressed{false};
    };
}

#endif //SPACEPIRATE_BUTTON_H
