//
// Created by roksa on 2026-12-28.
//

#include "Button.h"
#include "GameEngine/GUI/Theme/Theme.h"

#define NUM_FRAMES  3

namespace GameEngine::SpacePirate::GUI::Components::Button {
    bool Button::Update(const KeyBindings &key_bindings) {
        m_hover = CheckCollisionPointRec(GetMousePosition(), m_bounds);
        if (m_hover && IsMouseButtonPressed(key_bindings.interactKey)) m_pressed = true;

        bool clicked = false;
        if (IsMouseButtonReleased(key_bindings.interactKey)) {
            clicked = m_pressed && m_hover;
            m_pressed = false;
        }

        if (clicked && m_style.clickSound) {
            PlaySound(*m_style.clickSound);
        }

        return clicked;
    }

    void Button::Draw() const {
        const auto &theme = Theme::Get();
        const float alpha = IsEnabled() ? 1.0f : 0.4f;

        if (m_style.texture && m_style.texture->id != 0) {
            const float h = m_style.texture->height / 3.0f;
            const int frame = m_hover ? (m_pressed ? 2 : 1) : 0;
            const Rectangle source{0, frame * h, static_cast<float>(m_style.texture->width), h};
            DrawTexturePro(*m_style.texture, source, m_bounds, {0, 0}, 0.0f, Fade(theme.surface, alpha));
        } else {
            DrawRectangleRec(m_bounds, Fade(m_hover ? theme.accent : theme.surface, alpha));
        }

        const int width = MeasureText(m_text.c_str(), theme.fontSize);
        DrawText(m_text.c_str(), static_cast<int>(m_bounds.x + (m_bounds.width - width) / 2),
                 static_cast<int>(m_bounds.y + (m_bounds.height - theme.fontSize) / 2),
                 theme.fontSize, Fade(theme.buttonText, alpha));
    }
}
