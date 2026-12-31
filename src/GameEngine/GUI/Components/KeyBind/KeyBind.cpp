#include "KeyBind.h"

namespace GameEngine::SpacePirate::GUI::Components::KeyBind {
    static std::string KeyName(const int key) {
        if (key > KEY_SPACE && key <= KEY_GRAVE) return std::string(1, static_cast<char>(key));
        switch (key) {
            case KEY_SPACE: return "Space";
            case KEY_ENTER: return "Enter";
            case KEY_TAB: return "Tab";
            case KEY_LEFT_SHIFT: return "Left Shift";
            case KEY_LEFT_CONTROL: return "Left Ctrl";
            case KEY_LEFT_ALT: return "Left Alt";
            case KEY_UP: return "Up";
            case KEY_DOWN: return "Down";
            case KEY_LEFT: return "Left";
            case KEY_RIGHT: return "Right";
            default: return "Key " + std::to_string(key);
        }
    }

    bool KeyBind::Update(const KeyBindings &key_bindings) {
        m_hover = CheckCollisionPointRec(GetMousePosition(), Field());

        if (!m_listening) {
            if (m_hover && IsMouseButtonPressed(key_bindings.interactKey)) {
                while (GetKeyPressed() != 0) {} // drop older key presses
                m_listening = true;
            }
            return false;
        }

        const int key = GetKeyPressed();
        if (key == 0) return false;
        m_listening = false;
        if (key == KEY_ESCAPE || key == m_key) return false;
        m_key = key;
        return true;
    }

    void KeyBind::Draw() const {
        const auto &theme = Theme::Get();
        const Rectangle f = Field();
        DrawText(m_label.c_str(), static_cast<int>(m_bounds.x), static_cast<int>(m_bounds.y) + 15,
                 theme.fontSize, theme.text);
        DrawRectangleRec(f, m_hover || m_listening ? theme.accent : theme.surface);
        const std::string text = m_listening ? "Press a key..." : KeyName(m_key);
        DrawText(text.c_str(), static_cast<int>(f.x) + 10, static_cast<int>(f.y) + 7,
                 theme.fontSize, theme.buttonText);
    }
}
