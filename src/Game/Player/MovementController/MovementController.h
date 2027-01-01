//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_MOVEMENTCONTROLLER_H
#define SPACEPIRATE_MOVEMENTCONTROLLER_H

#include "raylib.h"
#include <GameEngine/KeyBindings.h>

namespace Game::SpacePirate {
    struct PlayerMovement {
        float speed{0};
        float acceleration{0};
        float drag{0};

        float boost_speed{0};
        float boost_drain{0};
        float boost_refill{0};
    };

    struct PlayerRotation {
        float maxPitch{0};
        float maxRoll{0};
        float returnDelay{0};
        float returnSpeed{0};
    };

    class MovementController {
    public:
        MovementController(PlayerMovement movementStats,
                           PlayerRotation rotationStats,
                           GameEngine::SpacePirate::KeyBindings keyBindings);

        bool move(float deltaTime, Vector3 &currentPos, const Vector3 &rotation);

        bool boost(float &current, float max, float deltaTime);

        bool rotate(float deltaTime, Vector3 &rotation);

        bool toggleMouseLock(void);

        float getSpeed(void) const { return m_speed; }

        void follow(const Vector3 &direction, float maxTurn, float deltaTime, Vector3 &rotation);

        void grip(float deltaTime, const Vector3 &rotation);

        void SetStats(const PlayerMovement &s) {
            m_stats = s;
            m_speed = s.speed;
        }

    private:
        Vector3 m_velocity{0.0f, 0.0f, 0.0f};

        float m_mouseIdleTimer{0.0f};
        float m_mouseSensitivity{0.003f};

        float m_speed{0.0f};
        float m_boostConsumption{0.0f};

        bool m_wasBoosting{false};
        bool m_boostLocked{false};
        bool m_assisted{false};

        PlayerMovement m_stats;
        PlayerRotation m_rotationStats;
        GameEngine::SpacePirate::KeyBindings m_keyBindings;
    };
}


#endif //SPACEPIRATE_MOVEMENTCONTROLLER_H
