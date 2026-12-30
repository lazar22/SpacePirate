//
// Created by roksa on 2026-12-30.
//

#include "settingsmenu.h"

namespace Game::SpacePirate::Menu {
    SettingsMenu::SettingsMenu(const nlohmann::json &config) {
        TraceLog(LOG_INFO, "SettingsMenu ctor ENTER");
        const float x = GetScreenWidth() / 2.0f - 100;

        (void) config;

        if (m_buttons.empty()) {
            m_buttons.push_back({"back", Button({x, 300, 200, 50}, "Go Back")});
        }
    }

    MenuAction SettingsMenu::Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) {
        auto action = MenuAction::None;
        bool hovered = false;

        for (auto &[id, button]: m_buttons) {
            if (button.Update(keyBindings)) {
                if (id == "back") action = MenuAction::MainMenu;
            }
            hovered = hovered || button.IsHovered();
        }

        if (IsKeyPressed(KEY_ENTER)) action = MenuAction::Play;

        const bool hand = hovered && action == MenuAction::None;
        SetMouseCursor(hand ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_ARROW);
        return action;
    }

    void SettingsMenu::Draw() const {
        for (const auto &entry: m_buttons) entry.button.Draw();
    }
}
