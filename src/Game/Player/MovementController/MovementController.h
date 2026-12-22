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


    class MovementController {
    public:
        MovementController(PlayerMovement movementStats, GameEngine::SpacePirate::KeyBindings keyBindings);

        bool move(float deltaTime, Vector3 &currentPos);

    private:
        Vector3 m_velocity{0.0f, 0.0f, 0.0f};

        PlayerMovement m_stats;

        GameEngine::SpacePirate::KeyBindings m_keyBindings;
    };
}


#endif //SPACEPIRATE_MOVEMENTCONTROLLER_H
