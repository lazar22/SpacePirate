#pragma once
#include <string>
#include <vector>
#include "GameEngine/GUI/Components/Button/Button.h"
#include "GameEngine/GUI/Theme/Theme.h"

namespace GameEngine::SpacePirate::GUI::Components::KeyBind {
    class KeyBind {
    public:
        KeyBind(const Rectangle bounds, std::string label, const int key)
            : m_bounds(bounds), m_label(std::move(label)), m_key(key) {
        }

        bool Update(const KeyBindings &key_bindings);

        void Draw(void) const;

        int GetKey(void) const { return m_key; }

        bool IsListening(void) const { return m_listening; }

        bool IsHovered(void) const { return m_hover; }

    private:
        Rectangle Field() const { return {m_bounds.x + m_bounds.width - 220, m_bounds.y + 8, 220, 34}; }

    private:
        Rectangle m_bounds;

        std::string m_label;

        int m_key;

        bool m_listening{false};
        bool m_hover{false};
    };
}
