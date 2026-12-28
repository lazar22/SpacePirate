//
// Created by roksa on 2026-12-28.
//

#include "Button.h"

#define NUM_FRAMES  3

namespace GameEngine::SpacePirate::GUI::Components::Button {
    bool Button::Update() {
        m_hover = CheckCollisionPointRec(GetMousePosition(), m_bounds);
        if (m_hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) m_pressed = true;

        bool clicked = false;
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            clicked = m_pressed && m_hover;
            m_pressed = false;
        }
        
        return clicked;
    }

    void Button::Draw() const {
        DrawRectangleRec(m_bounds, m_hover ? SKYBLUE : WHITE);
        const int width = MeasureText(m_text.c_str(), 20);
        DrawText(m_text.c_str(), static_cast<int>(m_bounds.x + (m_bounds.width - width) / 2),
                 static_cast<int>(m_bounds.y + (m_bounds.height - 20) / 2), 20, BLACK);
    }
}
