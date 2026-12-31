#pragma once
#include <string>
#include <vector>
#include "GameEngine/GUI/Components/Button/Button.h"
#include "GameEngine/GUI/Theme/Theme.h"

namespace GameEngine::SpacePirate::GUI::Components::Checkbox {
    class Checkbox {
    public:
        Checkbox(const Rectangle bounds, std::string label, const bool checked)
            : m_bounds(bounds), m_label(std::move(label)), m_checked(checked) {
        }

        bool Update(const KeyBindings &key_bindings);

        void Draw() const;

        bool IsChecked() const { return m_checked; }

        bool IsHovered() const { return m_hover; }

    private:
        Rectangle Box(void) const { return {m_bounds.x + m_bounds.width - 30, m_bounds.y + 10, 30, 30}; }
        Rectangle m_bounds;

        std::string m_label;

        bool m_checked;
        bool m_hover{false};
    };
}
