#include "TabBar.h"

namespace GameEngine::SpacePirate::GUI::Components::TabBar {
    // The active tab stands taller than the others, like a folder
    Rectangle TabBar::Tab(const int i) const {
        const float w = m_bounds.width / static_cast<float>(m_tabs.size());
        const float lift = i == m_active ? 0.0f : 12.0f;
        return {m_bounds.x + w * static_cast<float>(i), m_bounds.y + lift, w, m_bounds.height - lift};
    }

    bool TabBar::Update(const KeyBindings &key_bindings) {
        m_hover = false;
        for (int i = 0; i < static_cast<int>(m_tabs.size()); ++i) {
            if (!CheckCollisionPointRec(GetMousePosition(), Tab(i))) continue;
            m_hover = true;
            if (i != m_active && IsMouseButtonPressed(key_bindings.interactKey)) {
                m_active = i;
                return true;
            }
        }
        return false;
    }

    void TabBar::Draw() const {
        const auto &theme = Theme::Get();
        for (int i = 0; i < static_cast<int>(m_tabs.size()); ++i) {
            const Rectangle r = Tab(i);
            DrawRectangleRec(r, i == m_active ? theme.accent : theme.surface);
            DrawRectangleLinesEx(r, 2, GRAY);
            const int width = MeasureText(m_tabs[i].c_str(), theme.fontSize);
            DrawText(m_tabs[i].c_str(), static_cast<int>(r.x + (r.width - width) / 2),
                     static_cast<int>(r.y + (r.height - theme.fontSize) / 2), theme.fontSize, theme.buttonText);
        }
    }
}
