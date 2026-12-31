#include "Checkbox.h"

namespace GameEngine::SpacePirate::GUI::Components::Checkbox {
    bool Checkbox::Update(const KeyBindings &key_bindings) {
        m_hover = CheckCollisionPointRec(GetMousePosition(), m_bounds);
        if (!m_hover || !IsMouseButtonPressed(key_bindings.interactKey)) return false;
        m_checked = !m_checked;
        return true;
    }

    void Checkbox::Draw() const {
        const auto &theme = Theme::Get();
        const Rectangle box = Box();
        DrawText(m_label.c_str(), static_cast<int>(m_bounds.x), static_cast<int>(m_bounds.y) + 15,
                 theme.fontSize, theme.text);
        DrawRectangleRec(box, m_hover ? theme.accent : theme.surface);
        if (m_checked) DrawRectangleRec({box.x + 7, box.y + 7, 16, 16}, theme.buttonText);
    }
}
