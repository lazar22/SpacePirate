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

        bool move(float deltaTime, Vector3 &currentPos, Vector3 &rotation);

        bool rotate(float deltaTime, Vector3 &rotation);

    private:
        Vector3 m_velocity{0.0f, 0.0f, 0.0f};

        float m_mouseIdleTimer{0.0f};
        float m_mouseSensitivity{0.003f};

        PlayerMovement m_stats;
        PlayerRotation m_rotationStats;
        GameEngine::SpacePirate::KeyBindings m_keyBindings;
    };
}


#endif //SPACEPIRATE_MOVEMENTCONTROLLER_H
