//
// Created by roksa on 2026-12-29.
//

#ifndef SPACEPIRATE_SLIDER_H
#define SPACEPIRATE_SLIDER_H
#include "raylib.h"

#include <string>

#include "GameEngine/KeyBindings.h"
#include "GameEngine/GUI/Theme/Theme.h"

namespace GameEngine::SpacePirate::GUI::Components::Slider {
    struct SliderConfig {
        std::string label;
        float minValue;
        float maxValue;
        float value;
    };

    struct SliderStyle {
        Texture2D thumb;
        Texture2D track;
        Texture2D background;
    };

    class Slider {
    public:
        Slider(Rectangle bounds, const SliderConfig &config);

        void Draw(void) const;

        bool Update(const KeyBindings &key_bindings);

        float GetValue(void) const { return m_config.value; }

        void SetValue(float value);

        bool IsDragging(void) const { return m_dragging; }

    private:
        Rectangle GetThumbRect(void) const;

        Rectangle GetTrackRect(void) const;

    private:
        SliderConfig m_config;
        // SliderStyle m_style;

        Rectangle m_bounds;

        bool m_hover{false};
        bool m_dragging{false};

        const float m_thumbWidth = 16.0f;
    };
}

#endif //SPACEPIRATE_SLIDER_H
