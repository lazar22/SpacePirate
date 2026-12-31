#ifndef SPACEPIRATE_SETTINGSMENU_H
#define SPACEPIRATE_SETTINGSMENU_H

#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "Game/Menus/MenuInterface.h"
#include "GameEngine/GUI/Components/components.h"

namespace Game::SpacePirate::Menu {
    class SettingsMenu : public MenuInterface {
    public:
        explicit SettingsMenu(const nlohmann::json &config);

        MenuAction Update(const GameEngine::SpacePirate::KeyBindings &keyBindings) override;

        void Draw(void) const override;

    private:
        using Button = GameEngine::SpacePirate::GUI::Components::Button::Button;
        using Slider = GameEngine::SpacePirate::GUI::Components::Slider::Slider;
        using Checkbox = GameEngine::SpacePirate::GUI::Components::Checkbox::Checkbox;
        using Dropdown = GameEngine::SpacePirate::GUI::Components::Dropdown::Dropdown;
        using KeyBind = GameEngine::SpacePirate::GUI::Components::KeyBind::KeyBind;
        using TabBar = GameEngine::SpacePirate::GUI::Components::TabBar::TabBar;
        using Popup = GameEngine::SpacePirate::GUI::Components::Popup::Popup;

        struct Entry {
            std::string key; // name in settings.json
            std::variant<Slider, Checkbox, Dropdown, KeyBind> widget;
        };

        void Build(void);

        void Load(void);

        void Save(void);

        void Apply(void) const;

        void Store(Entry &entry);

        nlohmann::json m_config;
        std::vector<std::string> m_bindKeys;
        nlohmann::json m_saved;
        nlohmann::json m_current;

        std::vector<std::vector<Entry> > m_pages;
        std::optional<TabBar> m_tabs;
        std::optional<Button> m_back;
        Popup m_popup;
        Rectangle m_panel{};
        int m_active{0};
        float m_slide{0.0f};
        int m_width{0};
        int m_height{0};
    };
}

#endif //SPACEPIRATE_SETTINGSMENU_H
