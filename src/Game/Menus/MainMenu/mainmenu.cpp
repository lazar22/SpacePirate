//
// Created by roksa on 2026-12-28.
//

#include "mainmenu.h"

#include <iostream>

#include "raylib.h"

namespace Game::SpacePirate::Menu {
    MainMenu::MainMenu(const nlohmann::json &config) {
        const float x = GetScreenWidth() / 2.0f - 100;

        for (const auto &btn: config.value("buttons", nlohmann::json::array())) {
            m_buttons.push_back({
                btn.value("id", ""),
                Button({x, btn.value("y", 300.0f), 200, 50}, btn.value("text", ""))
            });
        }

        if (config.contains("title")) {
            label = new LabelInfo();

            const std::string titleText = config["title"].value("text", "");
            const float titleFontSize = config["title"].value("font", 40.0f);

            label->text = titleText.c_str();
            label->y = config["title"]["y"];
            label->font = titleFontSize;
            label->x = GetScreenWidth() / 2.0f - MeasureText(titleText.c_str(), titleFontSize) / 2;
            label->color = WHITE;
        }

        if (m_buttons.empty()) {
            m_buttons.push_back({"play", Button({x, 300, 200, 50}, "Play")});
            m_buttons.push_back({"quit", Button({x, 370, 200, 50}, "Quit")});
        }

        m_slider = new Slider({x, 600}, {"Test", 0, 100, 25});
    }

    MenuAction MainMenu::Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) {
        auto action = MenuAction::None;
        bool hovered = false;

        for (auto &[id, button]: m_buttons) {
            if (button.Update(keyBindings)) {
                if (id == "play") action = MenuAction::Play;
                else if (id == "settings") action = MenuAction::Settings;
                else if (id == "quit") action = MenuAction::Quit;
            }
            hovered = hovered || button.IsHovered();
        }

        m_slider->Update(keyBindings);

        if (IsKeyPressed(KEY_ENTER)) action = MenuAction::Play;

        const bool hand = hovered && action == MenuAction::None;
        SetMouseCursor(hand ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_ARROW);
        return action;
    }

    void MainMenu::Draw() const {
        DrawText(label->text.c_str(), label->x, label->y, label->font, label->color);
        for (const auto &entry: m_buttons) entry.button.Draw();

        m_slider->Draw();
    }
}
