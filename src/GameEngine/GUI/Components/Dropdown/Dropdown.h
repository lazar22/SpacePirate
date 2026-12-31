#pragma once
#include <string>
#include <vector>
#include "GameEngine/GUI/Components/Button/Button.h"
#include "GameEngine/GUI/Theme/Theme.h"

namespace GameEngine::SpacePirate::GUI::Components::Dropdown {
    class Dropdown {
    public:
        Dropdown(Rectangle bounds, std::string label, std::vector<std::string> options, const std::string &selected);

        bool Update(const KeyBindings &key_bindings);

        void Draw(void) const;

        void DrawList(void) const;

        const std::string &GetSelected(void) const { return m_options[m_index]; }

        bool IsOpen(void) const { return m_open; }

        bool IsHovered(void) const { return m_hover; }

    private:
        Rectangle Field(void) const { return {m_bounds.x + m_bounds.width - 220, m_bounds.y + 8, 220, 34}; }

        Rectangle Item(size_t i) const;

    private:
        Rectangle m_bounds;

        std::string m_label;
        std::vector<std::string> m_options;
        size_t m_index{0};

        bool m_open{false};
        bool m_hover{false};
    };
}
