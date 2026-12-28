//
// Created by roksa on 2026-12-28.
//

#include "mainmenu.h"

#include "raylib.h"

namespace Game::SpacePirate::Menu {
    MainMenu::MainMenu()
        : m_play({GetScreenWidth() / 2.0f - 100, 300, 200, 50}, "Play"),
          m_quit({GetScreenWidth() / 2.0f - 100, 370, 200, 50}, "Quit") {
    }

    MenuAction MainMenu::Update() {
        if (m_play.IsHovered() || m_quit.IsHovered()) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        } else {
            SetMouseCursor(MOUSE_CURSOR_ARROW);
        }

        if (m_play.Update() || IsKeyPressed(KEY_ENTER)) {
            SetMouseCursor(MOUSE_CURSOR_ARROW);
            return MenuAction::Play;
        }
        
        if (m_quit.Update()) return MenuAction::Quit;

        return MenuAction::None;
    }

    void MainMenu::Draw() const {
        DrawText("Space Pirate", GetScreenWidth() / 2 - MeasureText("Space Pirate", 40) / 2, 150, 40, WHITE);
        m_play.Draw();
        m_quit.Draw();
    }
}
