//
// Created by roksa on 2026-12-22.
//

#include "MovementController.h"

#include <iostream>
#include <ostream>

#include "raymath.h"

namespace Game::SpacePirate {
    MovementController::MovementController(const PlayerMovement movementStats,
                                           const PlayerRotation rotationStats,
                                           const GameEngine::SpacePirate::KeyBindings keyBindings) {
        m_stats = movementStats;
        m_rotationStats = rotationStats;
        m_keyBindings = keyBindings;

        m_speed = m_stats.speed;
    }

    bool MovementController::move(const float deltaTime, Vector3 &currentPos, const Vector3 &rotation) {
        Vector3 moveDir{0.0f, 0.0f, 0.0f};

        if (GameEngine::SpacePirate::IsBindingDown(m_keyBindings.forwardKey)) moveDir.z += 1.0f;
        if (GameEngine::SpacePirate::IsBindingDown(m_keyBindings.backwardKey)) moveDir.z -= 1.0f;

        const bool hasInput = Vector3LengthSqr(moveDir) > 0.0f;

        if (hasInput) {
            moveDir = Vector3Transform(moveDir, MatrixMultiply(MatrixRotateX(rotation.x), MatrixRotateY(rotation.y)));

            const float previous = Vector3Length(m_velocity);
            float limit = m_speed;
            if (previous > m_speed) limit += (previous - m_speed) * std::exp(-2.0f * deltaTime);

            m_velocity = Vector3Add(m_velocity, Vector3Scale(moveDir, m_stats.acceleration * deltaTime));

            if (Vector3LengthSqr(m_velocity) > limit * limit) {
                m_velocity = Vector3Scale(Vector3Normalize(m_velocity), limit);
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

    bool MovementController::boost(float &current, const float max, const float deltaTime) {
        const bool shift = GameEngine::SpacePirate::IsBindingDown(m_keyBindings.boostKey);
        if (!shift) m_boostLocked = false;

        const bool boosting = shift && !m_boostLocked && current > 0.0f;

        if (boosting != m_wasBoosting) {
            m_boostConsumption = 0.0f;
            m_wasBoosting = boosting;
        }

        const float rate = boosting ? m_stats.boost_drain : m_stats.boost_refill;
        m_boostConsumption += rate * deltaTime;

        if (boosting) {
            current = Clamp(current - m_boostConsumption * deltaTime, 0.0f, max);
            if (current <= 0.0f) m_boostLocked = true;
            m_speed = m_stats.boost_speed;
        } else {
            current = Clamp(current + m_boostConsumption * deltaTime, 0.0f, max);
            if (current >= max) m_boostConsumption = 0.0f;
            m_speed = m_stats.speed;
        }

        return boosting;
    }

    // Feels Wierd further work needed
    bool MovementController::rotate(const float deltaTime, Vector3 &rotation) {
        Vector2 mouse{0.0f, 0.0f};
        if (IsCursorHidden()) mouse = GetMouseDelta();

        if (Vector2LengthSqr(mouse) > 0.0f) {
            m_mouseIdleTimer = 0.0f;
            rotation.x = Clamp(rotation.x + mouse.y * m_mouseSensitivity,
                               -m_rotationStats.maxPitch, m_rotationStats.maxPitch);
            rotation.y -= mouse.x * m_mouseSensitivity;
            rotation.z = Clamp(rotation.z + mouse.x * m_mouseSensitivity,
                               -m_rotationStats.maxRoll, m_rotationStats.maxRoll);
        } else {
            m_mouseIdleTimer += deltaTime;
        }

        const bool mouseIdle = m_mouseIdleTimer > m_rotationStats.returnDelay;

        float turn = 0.0f;

        if (GameEngine::SpacePirate::IsBindingDown(m_keyBindings.leftKey)) turn -= 1.0f;
        if (GameEngine::SpacePirate::IsBindingDown(m_keyBindings.rightKey)) turn += 1.0f;

        const float blend = 1.0f - std::exp(-m_rotationStats.returnSpeed * deltaTime);

        if (mouseIdle) {
            if (!m_assisted) rotation.x = Lerp(rotation.x, 0.0f, blend);
            rotation.y -= turn * m_rotationStats.returnSpeed * deltaTime;
            rotation.z = Lerp(rotation.z, turn * m_rotationStats.maxRoll, blend);
        }

        m_assisted = false;
        return true;
    }

    bool MovementController::toggleMouseLock() {
        if (GameEngine::SpacePirate::IsBindingPressed(m_keyBindings.mouseLockKey)) {
            if (IsCursorHidden()) {
                EnableCursor();
            } else {
                DisableCursor();
            }
        } else {
            return false;
        }

        return true;
    }

    void MovementController::follow(const Vector3 &direction, const float maxTurn,
                                    const float deltaTime, Vector3 &rotation) {
        const float step = maxTurn * deltaTime;
        const float yawError = std::remainder(std::atan2(direction.x, direction.z) - rotation.y, 2.0f * PI);
        const float pitch = Clamp(std::asin(Clamp(-direction.y, -1.0f, 1.0f)),
                                  -m_rotationStats.maxPitch, m_rotationStats.maxPitch);

        rotation.y += Clamp(yawError, -step, step);
        rotation.x += Clamp(pitch - rotation.x, -step, step);
        m_assisted = true; // stops auto-level next frame
    }

    // Turns your velocity towards the nose, keeping the same speed
    void MovementController::grip(const float deltaTime, const Vector3 &rotation) {
        const float speed = Vector3Length(m_velocity);
        const Vector3 nose = Vector3Transform({0.0f, 0.0f, 1.0f},
                                              MatrixMultiply(MatrixRotateX(rotation.x), MatrixRotateY(rotation.y)));
        if (speed < 0.001f || Vector3DotProduct(m_velocity, nose) <= 0.0f) return;

        const Vector3 current = Vector3Scale(m_velocity, 1.0f / speed);
        const Vector3 turned = Vector3Lerp(current, nose, 1.0f - std::exp(-6.0f * deltaTime));
        m_velocity = Vector3Scale(Vector3Normalize(turned), speed);
    }
}
