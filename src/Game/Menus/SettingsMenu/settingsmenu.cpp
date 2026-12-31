#include "settingsmenu.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <fstream>

namespace Game::SpacePirate::Menu {
    namespace Popups = GameEngine::SpacePirate::GUI::Components::Popup;
    namespace Sliders = GameEngine::SpacePirate::GUI::Components::Slider;

    static constexpr const char *SETTINGS_PATH = "settings.json";

    // Accepts a raylib key code, a single character ("W") or a name ("SPACE")
    static int ParseKey(const nlohmann::json &value) {
        if (value.is_number_integer()) return value.get<int>();
        if (!value.is_string()) return KEY_NULL;

        const auto name = value.get<std::string>();
        if (name.size() == 1) return std::toupper(static_cast<unsigned char>(name[0]));

        static const std::pair<const char *, int> names[] = {
            {"SPACE", KEY_SPACE}, {"ENTER", KEY_ENTER}, {"TAB", KEY_TAB}, {"UP", KEY_UP},
            {"DOWN", KEY_DOWN}, {"LEFT", KEY_LEFT}, {"RIGHT", KEY_RIGHT},
            {"LEFT_SHIFT", KEY_LEFT_SHIFT}, {"LEFT_CONTROL", KEY_LEFT_CONTROL}, {"LEFT_ALT", KEY_LEFT_ALT}
        };
        for (const auto &[text, key]: names) {
            if (name == text) return key;
        }
        return KEY_NULL;
    }

    SettingsMenu::SettingsMenu(const nlohmann::json &config) : m_config(config) {
        Load();
        Apply();
        Build();
    }

    void SettingsMenu::Load() {
        // Defaults come from settingsmenu.json
        m_saved = nlohmann::json::object();
        m_bindKeys.clear();
        for (const auto &tab: m_config.value("tabs", nlohmann::json::array())) {
            for (const auto &item: tab.value("items", nlohmann::json::array())) {
                const auto key = item.value("key", "");
                const auto type = item.value("type", "");
                if (key.empty()) continue;

                if (type == "checkbox") {
                    m_saved[key] = item.value("default", false);
                } else if (type == "slider") {
                    m_saved[key] = item.value("default", item.value("min", 0.0f));
                } else if (type == "dropdown") {
                    const auto options = item.value("options", std::vector<std::string>{});
                    if (!options.empty()) m_saved[key] = item.value("default", options.front());
                } else if (type == "keybind") {
                    m_saved[key] = ParseKey(item.value("default", nlohmann::json()));
                    m_bindKeys.push_back(key);
                }
            }
        }
        if (m_saved.empty()) TraceLog(LOG_WARNING, "Settings menu config has no items");

        // The player's saved choices override the defaults
        std::ifstream file(SETTINGS_PATH);
        if (file) {
            const auto json = nlohmann::json::parse(file, nullptr, false);
            if (json.is_object()) {
                for (auto &[key, value]: m_saved.items()) {
                    if (!json.contains(key)) continue;
                    const auto &other = json.at(key);
                    if ((value.is_number() && other.is_number()) || value.type() == other.type()) value = other;
                }
            }
        }
        m_current = m_saved;
    }

    void SettingsMenu::Save() {
        std::ofstream file(SETTINGS_PATH);
        file << m_current.dump(4);
        file.close();
        if (!file) {
            TraceLog(LOG_WARNING, "Could not save %s", SETTINGS_PATH);
            return;
        }
        m_saved = m_current;
        Apply();
    }

    void SettingsMenu::Apply() const {
        // A setting that is not in the config is left alone
        if (m_saved.contains("master_volume")) SetMasterVolume(m_saved["master_volume"].get<float>());
        if (m_saved.contains("fps_limit")) {
            // "Unlimited" -> 0
            SetTargetFPS(std::atoi(m_saved["fps_limit"].get<std::string>().c_str()));
        }
        if (m_saved.contains("vsync")) {
            if (m_saved["vsync"].get<bool>()) SetWindowState(FLAG_VSYNC_HINT);
            else ClearWindowState(FLAG_VSYNC_HINT);
        }
        if (!m_saved.contains("resolution") && !m_saved.contains("window_mode")) return;

        // Back to a plain window first, then resize, then apply the mode
        if (IsWindowFullscreen()) ToggleFullscreen();
        if (IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) ToggleBorderlessWindowed();

        int w = 0, h = 0;
        const auto resolution = m_saved.value("resolution", std::string());
        if (std::sscanf(resolution.c_str(), "%dx%d", &w, &h) == 2) SetWindowSize(w, h);

        const auto mode = m_saved.value("window_mode", std::string("Windowed"));
        if (mode == "Fullscreen") ToggleFullscreen();
        else if (mode == "Borderless") ToggleBorderlessWindowed();
    }

    void SettingsMenu::Build() {
        m_width = GetScreenWidth();
        m_height = GetScreenHeight();
        m_panel = {m_width * 0.1f, 100.0f, m_width * 0.8f, m_height - 190.0f};

        const auto tabs = m_config.value("tabs", nlohmann::json::array());
        const float width = std::fmin(560.0f, m_panel.width - 60);
        const float x = m_panel.x + (m_panel.width - width) / 2;

        // clear + resize: the components can't be copy-assigned, so assign() does not compile
        m_pages.clear();
        m_pages.resize(tabs.empty() ? 1 : tabs.size());
        std::vector<std::string> names;

        for (size_t t = 0; t < tabs.size(); ++t) {
            names.push_back(tabs[t].value("name", "?"));
            int i = 0;
            for (const auto &item: tabs[t].value("items", nlohmann::json::array())) {
                const auto key = item.value("key", "");
                if (!m_current.contains(key)) continue;

                const auto type = item.value("type", "");
                const auto label = item.value("label", key);
                const Rectangle row{x, m_panel.y + 25 + i++ * 55.0f, width, 50};
                auto &page = m_pages[t];

                if (type == "checkbox") {
                    page.push_back({key, Checkbox(row, label, m_current[key].get<bool>())});
                } else if (type == "dropdown") {
                    page.push_back({
                        key, Dropdown(row, label, item.value("options", std::vector<std::string>{}),
                                      m_current[key].get<std::string>())
                    });
                } else if (type == "keybind") {
                    page.push_back({key, KeyBind(row, label, m_current[key].get<int>())});
                } else if (type == "slider") {
                    Sliders::SliderConfig config{};
                    config.label = label;
                    config.minValue = item.value("min", 0.0f);
                    config.maxValue = item.value("max", 1.0f);
                    config.value = m_current[key].get<float>();
                    page.push_back({key, Slider(row, config)});
                }
            }
        }
        if (names.empty()) names.push_back("Settings");

        m_tabs.emplace(Rectangle{m_panel.x, 52, m_panel.width, 48}, names, m_active);
        m_back.emplace(Rectangle{m_panel.x, m_height - 70.0f, 200, 50},
                       m_config.value("back_text", "Go Back"));
    }

    void SettingsMenu::Store(Entry &entry) {
        auto &value = m_current[entry.key];
        if (auto *slider = std::get_if<Slider>(&entry.widget)) value = slider->GetValue();
        else if (auto *box = std::get_if<Checkbox>(&entry.widget)) value = box->IsChecked();
        else if (auto *drop = std::get_if<Dropdown>(&entry.widget)) value = drop->GetSelected();
        else if (auto *bind = std::get_if<KeyBind>(&entry.widget)) {
            const int key = bind->GetKey();
            const int old = value.get<int>();
            bool swapped = false;
            // If another action already uses the key, swap the two
            for (const auto &name: m_bindKeys) {
                if (name != entry.key && m_current[name] == key) {
                    m_current[name] = old;
                    swapped = true;
                }
            }
            value = key;
            if (swapped) Build(); // refresh labels; "entry" is invalid after this
        }
    }

    MenuAction SettingsMenu::Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) {
        if (GetScreenWidth() != m_width || GetScreenHeight() != m_height) Build();

        SetMouseCursor(MOUSE_CURSOR_ARROW);

        if (m_popup.IsOpen()) {
            switch (m_popup.Update(keyBindings)) {
                case Popups::Result::Save:
                    Save();
                    // stay here if saving failed
                    return m_current == m_saved ? MenuAction::MainMenu : MenuAction::None;
                case Popups::Result::Discard:
                    m_current = m_saved;
                    Build();
                    return MenuAction::MainMenu;
                default:
                    return MenuAction::None;
            }
        }

        if (m_slide != 0.0f) {
            // no input while the page is moving
            m_slide *= std::exp(-18.0f * GetFrameTime());
            if (std::fabs(m_slide) < 1.0f) m_slide = 0.0f;
            return MenuAction::None;
        }

        auto &page = m_pages[m_active];

        // An open dropdown or a listening key bind gets all the input
        for (auto &entry: page) {
            const auto *drop = std::get_if<Dropdown>(&entry.widget);
            const auto *bind = std::get_if<KeyBind>(&entry.widget);
            if ((drop && drop->IsOpen()) || (bind && bind->IsListening())) {
                if (std::visit([&](auto &w) { return w.Update(keyBindings); }, entry.widget)) Store(entry);
                return MenuAction::None;
            }
        }

        if ((IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) && IsKeyPressed(KEY_S)) Save();

        if (m_tabs->Update(keyBindings)) {
            const int next = m_tabs->GetActive();
            m_slide = next > m_active ? m_panel.width : -m_panel.width;
            m_active = next;
            return MenuAction::None;
        }

        bool hovered = m_tabs->IsHovered();
        for (auto &entry: page) {
            const bool changed = std::visit([&](auto &w) { return w.Update(keyBindings); }, entry.widget);
            if (const auto *box = std::get_if<Checkbox>(&entry.widget)) hovered = hovered || box->IsHovered();
            if (const auto *drop = std::get_if<Dropdown>(&entry.widget)) {
                hovered = hovered || drop->IsHovered();
                if (drop->IsOpen()) break;
            }
            if (const auto *bind = std::get_if<KeyBind>(&entry.widget)) {
                hovered = hovered || bind->IsHovered();
                if (bind->IsListening()) break;
            }
            if (changed) {
                Store(entry);
                break;
            }
        }

        const bool back = m_back->Update(keyBindings);
        SetMouseCursor(hovered || m_back->IsHovered() ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_ARROW);

        if (back || IsKeyPressed(KEY_ESCAPE)) {
            if (m_current == m_saved) return MenuAction::MainMenu;
            m_popup.Open("You have unsaved changes");
        }
        return MenuAction::None;
    }

    void SettingsMenu::Draw() const {
        const auto &theme = GameEngine::SpacePirate::GUI::Theme::Get();

        DrawRectangleRec(m_panel, Fade(BLACK, 0.6f));
        DrawRectangleLinesEx(m_panel, 2, theme.accent);
        m_tabs->Draw();

        BeginScissorMode(static_cast<int>(m_panel.x), static_cast<int>(m_panel.y),
                         static_cast<int>(m_panel.width), static_cast<int>(m_panel.height));
        BeginMode2D(Camera2D{{m_slide, 0}, {0, 0}, 0.0f, 1.0f});
        for (const auto &entry: m_pages[m_active]) {
            std::visit([](const auto &w) { w.Draw(); }, entry.widget);
        }
        EndMode2D();
        EndScissorMode();

        for (const auto &entry: m_pages[m_active]) {
            if (const auto *drop = std::get_if<Dropdown>(&entry.widget)) drop->DrawList();
        }

        m_back->Draw();
        DrawText(m_current == m_saved ? "Ctrl+S to save" : "Unsaved changes - Ctrl+S to save",
                 static_cast<int>(m_panel.x) + 220, m_height - 55, theme.fontSize, theme.text);
        m_popup.Draw();
    }
}
