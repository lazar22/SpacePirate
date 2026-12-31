#pragma once
#include <string>
#include <vector>
#include "GameEngine/GUI/Components/Button/Button.h"
#include "GameEngine/GUI/Theme/Theme.h"

namespace GameEngine::SpacePirate::GUI::Components::Popup {
    enum class Result { None, Save, Discard, Cancel };

    class Popup {
    public:
        void Open(std::string message);

        Result Update(const KeyBindings &key_bindings);

        void Draw(void) const;

        bool IsOpen(void) const { return m_open; }

    private:
        std::string m_message;
        std::vector<Button::Button> m_buttons; // Save, Discard, Cancel
        bool m_open{false};
    };
}
