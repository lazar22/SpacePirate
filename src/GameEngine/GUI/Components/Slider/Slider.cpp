//
// Created by roksa on 2026-12-29.
//

#include "Slider.h"

#include <algorithm>
#include <cmath>

#include "raymath.h"

namespace GameEngine::SpacePirate::GUI::Components::Slider {
    Slider::Slider(Rectangle bounds, const SliderConfig &config) {
        m_bounds = bounds;
        m_config = config;

        SetValue(m_config.value);
    }

    void Slider::Draw(void) const {
        const auto &theme = Theme::Get();
        const Rectangle track = GetTrackRect();
        const Rectangle thumb = GetThumbRect();
        const float range = m_config.maxValue - m_config.minValue;
        const float t = range > 0.0f ? (m_config.value - m_config.minValue) / range : 0.0f;

        DrawText(TextFormat("%s: %.0f%%", m_config.label.c_str(), t * 100.0f),
                 static_cast<int>(m_bounds.x), static_cast<int>(m_bounds.y), theme.fontSize, theme.text);
        DrawRectangleRec(track, theme.surface);
        DrawRectangleRec({track.x, track.y, thumb.x + thumb.width / 2 - track.x, track.height}, theme.accent);
        DrawRectangleRec(thumb, (m_hover || m_dragging) ? theme.accent : theme.surface);
    }

    bool Slider::Update(const KeyBindings &key_bindings) {
        const Vector2 mousePos = GetMousePosition();
        const Rectangle hitArea = {m_bounds.x - 8.0f, m_bounds.y, m_bounds.width + 16.0f, m_bounds.height};

        m_hover = CheckCollisionPointRec(mousePos, hitArea);

        if (m_hover && IsMouseButtonPressed(key_bindings.interactKey)) {
            m_dragging = true;
        }

        if (m_dragging && IsMouseButtonReleased(key_bindings.interactKey)) {
            m_dragging = false;
        }

        if (!m_dragging) {
            return false;
        }

        const Rectangle track = GetTrackRect();
        const float unusable = std::max(1.0f, track.width - m_thumbWidth);
        const float t = std::clamp((mousePos.x - track.x - m_thumbWidth * 0.5f) / unusable, 0.0f, 1.0f);
        const float nextValue = m_config.minValue + t * (m_config.maxValue - m_config.minValue);

        if (std::fabs(nextValue - m_config.value) > 1e-4f) {
            m_config.value = nextValue;
            return true;
        }

        return false;
    }

    void Slider::SetValue(const float value) {
        if (m_config.maxValue <= m_config.minValue) {
            m_config.value = m_config.minValue;
            return;
        }

        m_config.value = Clamp(value, m_config.minValue, m_config.maxValue);
    }

    Rectangle Slider::GetThumbRect() const {
        const Rectangle track = GetTrackRect();
        const float t = (m_config.maxValue > m_config.minValue)
                            ? (m_config.value - m_config.minValue) / (m_config.maxValue - m_config.minValue)
                            : 0.0f;

        const float x = track.x + t * (track.width - m_thumbWidth);
        const float y = track.y - (m_bounds.height * 0.35f - track.height) * 0.5f;

        return {
            x,
            y,
            m_thumbWidth,
            m_bounds.height * 0.35f
        };
    }

    Rectangle Slider::GetTrackRect() const {
        return {
            m_bounds.x,
            m_bounds.y + m_bounds.height * 0.55f,
            m_bounds.width,
            8.0f
        };
    }
}
