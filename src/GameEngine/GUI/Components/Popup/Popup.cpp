#include "Popup.h"

namespace GameEngine::SpacePirate::GUI::Components::Popup {
    void Popup::Open(std::string message) {
        m_message = std::move(message);
        const float x = GetScreenWidth() / 2.0f - 230;
        const float y = GetScreenHeight() / 2.0f + 10;
        m_buttons.clear();
        m_buttons.push_back(Button::Button({x, y, 140, 45}, "Save"));
        m_buttons.push_back(Button::Button({x + 160, y, 140, 45}, "Discard"));
        m_buttons.push_back(Button::Button({x + 320, y, 140, 45}, "Cancel"));
        m_open = true;
    }

    Result Popup::Update(const KeyBindings &key_bindings) {
        auto result = Result::None;
        const Result results[] = {Result::Save, Result::Discard, Result::Cancel};
        for (size_t i = 0; i < m_buttons.size(); ++i) {
            if (m_buttons[i].Update(key_bindings)) result = results[i];
        }
        if (IsKeyPressed(KEY_ESCAPE)) result = Result::Cancel;
        if (result != Result::None) m_open = false;
        return result;
    }

    void Popup::Draw() const {
        if (!m_open) return;
        const auto &theme = Theme::Get();
        const float cx = GetScreenWidth() / 2.0f;
        const float cy = GetScreenHeight() / 2.0f;
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.7f));
        DrawRectangleRec({cx - 260, cy - 90, 520, 180}, DARKBLUE);
        DrawRectangleLinesEx({cx - 260, cy - 90, 520, 180}, 2, theme.accent);
        DrawText(m_message.c_str(), static_cast<int>(cx) - MeasureText(m_message.c_str(), theme.fontSize) / 2,
                 static_cast<int>(cy) - 50, theme.fontSize, theme.text);
        for (const auto &button: m_buttons) button.Draw();
    }
}
