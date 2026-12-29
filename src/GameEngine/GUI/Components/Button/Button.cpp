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

        if (clicked && m_style.clickSound) {
            PlaySound(*m_style.clickSound);
        }

        return clicked;
    }

    void Button::Draw() const {
        if (m_style.texture && m_style.texture->id != 0) {
            const float h = m_style.texture->height / 3.0f;
            const int frame = m_hover ? (m_pressed ? 2 : 1) : 0;
            const Rectangle source{0, frame * h, static_cast<float>(m_style.texture->width), h};
            DrawTexturePro(*m_style.texture, source, m_bounds, {0, 0}, 0.0f, WHITE);
        } else {
            DrawRectangleRec(m_bounds, m_hover ? SKYBLUE : WHITE);
        }

        const int width = MeasureText(m_text.c_str(), 20);
        DrawText(m_text.c_str(), static_cast<int>(m_bounds.x + (m_bounds.width - width) / 2),
                 static_cast<int>(m_bounds.y + (m_bounds.height - 20) / 2), 20, BLACK);
    }
}
