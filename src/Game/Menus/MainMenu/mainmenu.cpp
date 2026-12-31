//
// Created by roksa on 2026-12-28.
//

#include "mainmenu.h"

#include "raylib.h"
#include "GameEngine/SaveSystem/SaveSystem.h"

namespace Game::SpacePirate::Menu {
    MainMenu::MainMenu(const nlohmann::json &config) : m_config(config) {
        m_canContinue = GameEngine::SpacePirate::SaveSystem::LoadLatest().has_value();
        Build();
    }

    // Everything that depends on the window size lives here
    void MainMenu::Build() {
        m_width = GetScreenWidth();
        const float x = m_width / 2.0f - 100;

        m_buttons.clear();
        label.reset();

        for (const auto &btn: m_config.value("buttons", nlohmann::json::array())) {
            const std::string id = btn.value("id", "");
            const Rectangle bounds{x, btn.value("y", 300.0f), 200, 50};
            const bool enabled = (id != "continue") || m_canContinue;

            m_buttons.push_back({id, Button(bounds, btn.value("text", ""), {}, enabled)});
        }

        if (m_config.contains("title")) {
            const auto &title = m_config["title"];
            label.emplace();
            label->text = title.value("text", "");
            label->font = title.value("font", 40.0f);
            label->y = title.value("y", 100.0f);
            label->x = m_width / 2.0f - MeasureText(label->text.c_str(), label->font) / 2.0f;
            label->color = WHITE;
        }

        if (m_buttons.empty()) {
            m_buttons.push_back({"play", Button({x, 300, 200, 50}, "Play")});
            m_buttons.push_back({"quit", Button({x, 370, 200, 50}, "Quit")});
        }
    }

    MenuAction MainMenu::Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) {
        if (GetScreenWidth() != m_width) Build();

        auto action = MenuAction::None;
        bool hovered = false;

        for (auto &[id, button]: m_buttons) {
            if (!button.IsEnabled()) continue;

            if (button.Update(keyBindings)) {
                if (id == "play") action = MenuAction::Play;
                else if (id == "continue") action = MenuAction::Continue;
                else if (id == "settings") action = MenuAction::Settings;
                else if (id == "quit") action = MenuAction::Quit;
            }
            hovered = hovered || button.IsHovered();
        }

        const bool hand = hovered && action == MenuAction::None;
        SetMouseCursor(hand ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_ARROW);
        return action;
    }

    void MainMenu::Draw() const {
        if (label) DrawText(label->text.c_str(), label->x, label->y, label->font, label->color);
        for (const auto &entry: m_buttons) {
            entry.button.Draw();
        }
    }
}
