#include "Dropdown.h"

namespace GameEngine::SpacePirate::GUI::Components::Dropdown {
    Dropdown::Dropdown(Rectangle bounds, std::string label, std::vector<std::string> options,
                       const std::string &selected)
        : m_bounds(bounds), m_label(std::move(label)), m_options(std::move(options)) {
        for (size_t i = 0; i < m_options.size(); ++i) {
            if (m_options[i] == selected) m_index = i;
        }
    }

    Rectangle Dropdown::Item(const size_t i) const {
        const Rectangle f = Field();
        return {f.x, f.y + f.height * static_cast<float>(i + 1), f.width, f.height};
    }

    bool Dropdown::Update(const KeyBindings &key_bindings) {
        const Vector2 mouse = GetMousePosition();
        m_hover = CheckCollisionPointRec(mouse, Field());
        bool changed = false;
        const bool pressed = IsMouseButtonPressed(key_bindings.interactKey);

        if (m_open) {
            for (size_t i = 0; i < m_options.size(); ++i) {
                if (!CheckCollisionPointRec(mouse, Item(i))) continue;
                m_hover = true;
                if (pressed) {
                    changed = i != m_index;
                    m_index = i;
                }
            }
            if (pressed || IsKeyPressed(KEY_ESCAPE)) m_open = false;
        } else if (pressed && m_hover) {
            m_open = true;
        }
        return changed;
    }

    void Dropdown::Draw() const {
        const auto &theme = Theme::Get();
        const Rectangle f = Field();
        DrawText(m_label.c_str(), static_cast<int>(m_bounds.x), static_cast<int>(m_bounds.y) + 15,
                 theme.fontSize, theme.text);
        DrawRectangleRec(f, m_hover && !m_open ? theme.accent : theme.surface);
        DrawText(GetSelected().c_str(), static_cast<int>(f.x) + 10, static_cast<int>(f.y) + 7,
                 theme.fontSize, theme.buttonText);
        DrawText(m_open ? "^" : "v", static_cast<int>(f.x + f.width) - 22, static_cast<int>(f.y) + 7,
                 theme.fontSize, theme.buttonText);
    }

    void Dropdown::DrawList() const {
        if (!m_open) return;
        const auto &theme = Theme::Get();
        for (size_t i = 0; i < m_options.size(); ++i) {
            const Rectangle r = Item(i);
            const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
            DrawRectangleRec(r, hover ? theme.accent : theme.surface);
            DrawRectangleLinesEx(r, 1, GRAY);
            DrawText(m_options[i].c_str(), static_cast<int>(r.x) + 10, static_cast<int>(r.y) + 7,
                     theme.fontSize, theme.buttonText);
        }
    }
}
