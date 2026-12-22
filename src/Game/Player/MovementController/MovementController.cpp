//
// Created by roksa on 2026-12-22.
//

#include "MovementController.h"

#include <iostream>
#include <ostream>

#include "raymath.h"

namespace Game::SpacePirate {
    MovementController::MovementController(const PlayerMovement movementStats,
                                           const GameEngine::SpacePirate::KeyBindings keyBindings) {
        m_stats = movementStats;
        m_keyBindings = keyBindings;
    }

    bool MovementController::move(const float deltaTime, Vector3 &currentPos) {
        Vector3 moveDir{0.0f, 0.0f, 0.0f};

        if (IsKeyDown(m_keyBindings.forwardKey)) moveDir.z += 1.0f;
        if (IsKeyDown(m_keyBindings.backwardKey)) moveDir.z -= 1.0f;
        if (IsKeyDown(m_keyBindings.leftKey)) moveDir.x += 1.0f;
        if (IsKeyDown(m_keyBindings.rightKey)) moveDir.x -= 1.0f;


        const bool hasInput = Vector3LengthSqr(moveDir) > 0.0f;

        if (hasInput) {
            moveDir = Vector3Normalize(moveDir);
            m_velocity = Vector3Add(m_velocity, Vector3Scale(moveDir, m_stats.acceleration * deltaTime));

            const float speedSq = Vector3LengthSqr(m_velocity);
            if (speedSq > m_stats.speed * m_stats.speed) {
                m_velocity = Vector3Scale(Vector3Normalize(m_velocity), m_stats.speed);
            }
        } else {
            const float dumping = std::exp(-m_stats.drag * deltaTime);
            m_velocity = Vector3Scale(m_velocity, dumping);

            if (Vector3LengthSqr(m_velocity) < 0.0001f) {
                m_velocity = {0.0f, 0.0f, 0.0f};
            }
        }

        if (Vector3LengthSqr(m_velocity) == 0.0f) {
            return false;
        }

        currentPos = Vector3Add(currentPos, Vector3Scale(m_velocity, deltaTime));
        return true;
    }
}
