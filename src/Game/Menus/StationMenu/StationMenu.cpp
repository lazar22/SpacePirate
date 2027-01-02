#include "StationMenu.h"

#include <algorithm>
#include <vector>
#include "GameEngine/GUI/Components/components.h"
#include "GameEngine/GUI/Theme/Theme.h"

namespace Game::SpacePirate {
    using namespace GameEngine::SpacePirate;
    using namespace GameEngine::SpacePirate::GUI;

    namespace {
        using Button = Components::Button::Button;

        constexpr float ROW_HEIGHT = 90.0f;
        constexpr float SCROLL_STEP = 45.0f;

        struct Row {
            std::string id, name, icon;
            int level, max, cost;
        };

        std::vector<Row> Rows(const nlohmann::json &catalog, const nlohmann::json &upgrades) {
            std::vector<Row> rows;
            for (const auto &u: catalog) {
                const std::string id = u.at("id");
                const auto state = upgrades.value(id, nlohmann::json::object());
                const auto &costs = u.at("costs");
                const int max = std::min(state.value("max", 0), static_cast<int>(costs.size()));
                if (max <= 0) continue; // this ship can't have it
                const int level = std::clamp(state.value("level", 0), 0, max);
                rows.push_back({
                    id, u.value("name", id), u.value("icon", ""), level, max,
                    level < max ? costs[level].get<int>() : 0
                });
            }
            return rows;
        }

        Rectangle Panel() {
            const float w = std::min(800.0f, GetScreenWidth() - 80.0f);
            const float h = std::min(600.0f, GetScreenHeight() - 80.0f);
            return {(GetScreenWidth() - w) / 2, (GetScreenHeight() - h) / 2, w, h};
        }

        // The scrollable area under the title
        Rectangle ListView() {
            const Rectangle p = Panel();
            return {p.x, p.y + 70, p.width, p.height - 90};
        }

        float MaxScroll(const size_t count) {
            return std::max(0.0f, count * ROW_HEIGHT - ListView().height);
        }

        Button BuyButton(const Row &row, const size_t i, const float scroll, const int credits) {
            const Rectangle p = Panel();
            const bool maxed = row.level >= row.max;
            const std::string text = maxed ? "MAX" : "Buy $" + std::to_string(row.cost);
            return Button({p.x + p.width - 180, ListView().y + i * ROW_HEIGHT - scroll, 150, ROW_HEIGHT - 12},
                          text, {}, !maxed && credits >= row.cost);
        }

        Button CloseButton() {
            const Rectangle p = Panel();
            return Button({p.x + p.width - 25, p.y - 20, 44, 44}, "X");
        }

        Button OkButton() {
            return Button({GetScreenWidth() / 2.0f - 60, GetScreenHeight() / 2.0f + 20, 120, 44}, "OK");
        }

        void CenterText(const char *text, const Rectangle r, int size, const Color color) {
            while (size > 8 && MeasureText(text, size) > r.width - 8) size--;
            DrawText(text, r.x + (r.width - MeasureText(text, size)) / 2,
                     r.y + (r.height - size) / 2, size, color);
        }
    }

    StationMenu::~StationMenu() {
        for (const auto &[path, texture]: m_icons)
            if (texture.id != 0) UnloadTexture(texture);
    }

    Texture2D StationMenu::Icon(const std::string &path) {
        if (const auto it = m_icons.find(path); it != m_icons.end()) return it->second;
        Texture2D texture{};
        if (!path.empty()) texture = LoadTexture(path.c_str());
        return m_icons[path] = texture;
    }

    void StationMenu::Build(const nlohmann::json &upgrades, const int credits) {
        m_width = GetScreenWidth();
        m_height = GetScreenHeight();
        m_buttons.clear();

        if (m_screen == Screen::Dialog) {
            m_buttons.push_back(OkButton());
            return;
        }

        m_buttons.push_back(CloseButton()); // index 0, then one per row
        const auto rows = Rows(m_catalog, upgrades);
        m_scroll = std::clamp(m_scroll, 0.0f, MaxScroll(rows.size()));
        for (size_t i = 0; i < rows.size(); i++)
            m_buttons.push_back(BuyButton(rows[i], i, m_scroll, credits));
    }

    void StationMenu::Open(const Screen screen) {
        m_screen = screen;
        m_scroll = 0.0f;
        m_restoreLock = IsCursorHidden();
        if (m_restoreLock) EnableCursor();
    }

    void StationMenu::Close() {
        m_screen = Screen::None;
        if (m_restoreLock) DisableCursor();
        SetMouseCursor(MOUSE_CURSOR_ARROW);
    }

    bool StationMenu::Update(const bool inRange, nlohmann::json &upgrades, int &credits,
                             const KeyBindings &keys) {
        m_inRange = inRange;
        for (const auto &u: m_catalog) Icon(u.value("icon", "")); // cached after first load

        if (m_screen == Screen::None) {
            if (!inRange) return false;
            if (IsBindingPressed(keys.upgradeStore)) Open(Screen::Upgrade);
            else if (IsBindingPressed(keys.shipStore)) {
                m_message = "Shop: work in progress";
                Open(Screen::Dialog);
            } else if (IsBindingPressed(keys.stationGuild)) {
                m_message = "Quests: work in progress";
                Open(Screen::Dialog);
            }
            if (m_screen != Screen::None) Build(upgrades, credits);
            return false;
        }

        if (IsBindingPressed(keys.exit)) {
            Close();
            return false;
        }

        bool rebuild = m_width != GetScreenWidth() || m_height != GetScreenHeight();
        const float wheel = GetMouseWheelMove();
        if (m_screen == Screen::Upgrade && wheel != 0.0f) {
            m_scroll -= wheel * SCROLL_STEP; // Build clamps it
            rebuild = true;
        }
        if (rebuild) Build(upgrades, credits);

        // Buttons scrolled out of view must not react
        const bool inList = CheckCollisionPointRec(GetMousePosition(), ListView());
        const auto active = [&](const size_t i) { return i == 0 || inList; };

        int clicked = -1;
        bool hovering = false;
        for (size_t i = 0; i < m_buttons.size(); i++) {
            auto &button = m_buttons[i];
            if (!active(i) || !button.IsEnabled()) continue;
            if (button.Update(keys)) clicked = static_cast<int>(i);
            if (button.IsHovered()) hovering = true;
        }
        SetMouseCursor(hovering ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_ARROW);

        if (clicked < 0) return false;

        if (m_screen == Screen::Dialog || clicked == 0) {
            // OK or X
            Close();
            return false;
        }

        const Row row = Rows(m_catalog, upgrades).at(clicked - 1);
        credits -= row.cost;
        upgrades[row.id]["level"] = row.level + 1;
        Build(upgrades, credits); // new prices and disabled states
        return true;
    }

    void StationMenu::Draw(const nlohmann::json &upgrades, const int credits,
                           const KeyBindings &bindings) const {
        const auto &theme = Theme::Get();
        const int font = static_cast<int>(theme.fontSize);

        if (m_screen == Screen::None) {
            if (!m_inRange) return;
            const int keys[] = {bindings.shipStore, bindings.upgradeStore, bindings.stationGuild};
            const char *labels[] = {"Shop", "Upgrade", "Quest"};
            float x = GetScreenWidth() / 2.0f - 240;
            const float y = GetScreenHeight() - 90.0f;
            for (int i = 0; i < 3; i++, x += 170) {
                DrawRectangleRounded({x, y, 150, 44}, 1.0f, 12, Fade(theme.promptBackground, 0.7f));
                DrawCircle(x + 22, y + 22, 16, theme.promptText);
                const char *name = keys[i] >= MOUSE_OFFSET
                                       ? TextFormat("M%d", keys[i] - MOUSE_OFFSET + 1)
                                       : keys[i] > 32 && keys[i] < 127
                                             ? TextFormat("%c", keys[i])
                                             : "?";
                CenterText(name, {x + 6, y + 6, 32, 32}, font, theme.promptBackground);
                DrawText(labels[i], x + 48, y + (44 - font) / 2, font, theme.promptText);
            }
            return;
        }

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(theme.overlay, 0.5f));

        if (m_screen == Screen::Dialog) {
            const Rectangle box{GetScreenWidth() / 2.0f - 200, GetScreenHeight() / 2.0f - 80, 400, 160};
            DrawRectangleRounded(box, 0.2f, 12, theme.surface);
            CenterText(m_message.c_str(), {box.x, box.y + 20, box.width, 40}, font + 4, theme.panelText);
            for (const auto &button: m_buttons) button.Draw();
            return;
        }

        const Rectangle p = Panel();
        DrawRectangleRounded(p, 0.15f, 16, theme.surface);
        DrawText(TextFormat("Upgrades    $%d", credits), p.x + 30, p.y + 25, font + 6, theme.panelText);

        const auto rows = Rows(m_catalog, upgrades);
        const Rectangle view = ListView();
        constexpr float h = ROW_HEIGHT;

        BeginScissorMode(view.x, view.y, view.width, view.height);
        for (size_t i = 0; i < rows.size(); i++) {
            const Row &row = rows[i];
            const Rectangle square{p.x + 30, view.y + i * h - m_scroll, h - 12, h - 12};
            DrawRectangleRounded(square, 0.25f, 8, Fade(theme.accent, 0.3f));

            const auto it = m_icons.find(row.icon);
            if (it != m_icons.end() && it->second.id != 0) {
                const Texture2D &t = it->second;
                DrawTexturePro(t, {0, 0, (float) t.width, (float) t.height},
                               {square.x + 6, square.y + 6, square.width - 12, square.height - 12},
                               {0, 0}, 0.0f, WHITE);
            } else {
                CenterText(row.name.c_str(), square, font - 2, theme.panelText);
            }

            const float start = square.x + square.width + 25;
            const float space = p.x + p.width - 205 - start; // up to the Buy button
            const float width = std::min(28.0f, space / (row.max * 1.5f));
            const float gap = (space - width * row.max) / (row.max + 1);
            for (int n = 0; n < row.max; n++) {
                const Rectangle pip{start + gap + n * (width + gap), square.y, width, square.height};
                DrawRectangleRounded(pip, 0.5f, 8, n < row.level ? theme.accent : theme.pipEmpty);
                DrawRectangleRoundedLines(pip, 0.5f, 8, theme.pipOutline);
            }
        }
        for (size_t i = 1; i < m_buttons.size(); i++) m_buttons[i].Draw();
        EndScissorMode();

        // Scrollbar
        if (const float maxScroll = MaxScroll(rows.size()); maxScroll > 0.0f) {
            const float thumb = view.height * view.height / (view.height + maxScroll);
            const float y = view.y + (view.height - thumb) * (m_scroll / maxScroll);
            DrawRectangleRounded({p.x + p.width - 18, y, 6, thumb}, 1.0f, 6, theme.accent);
        }

        if (!m_buttons.empty()) m_buttons[0].Draw(); // close button sits outside the list
    }
}
