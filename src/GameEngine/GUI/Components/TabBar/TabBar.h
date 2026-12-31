#pragma once
#include <string>
#include <vector>
#include "GameEngine/GUI/Components/Button/Button.h"
#include "GameEngine/GUI/Theme/Theme.h"

namespace GameEngine::SpacePirate::GUI::Components::TabBar {
    class TabBar {
    public:
        TabBar(const Rectangle bounds, std::vector<std::string> tabs, const int active)
            : m_bounds(bounds), m_tabs(std::move(tabs)), m_active(active) {
        }

        bool Update(const KeyBindings &key_bindings);

        void Draw(void) const;

        int GetActive(void) const { return m_active; }

        bool IsHovered(void) const { return m_hover; }

    private:
        Rectangle Tab(int i) const;

    private:
        Rectangle m_bounds;

        std::vector<std::string> m_tabs;

        int m_active;
        bool m_hover{false};
    };
}
