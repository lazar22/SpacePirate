//
// Created by roksa on 2026-12-22.
//

#include "PlayerController.h"

#include <iostream>
#include <ostream>

#include "raymath.h"

namespace Game::SpacePirate {
    PlayerController::PlayerController(const Vector3 startPos, GameEngine::SpacePirate::KeyBindings keyBindings) {
        PlayerMovement stats;
        stats.speed = m_speed;
        stats.acceleration = m_acceleration;
        stats.drag = m_drag;

        m_movementController = new MovementController(stats, keyBindings);
        m_currentPos = startPos;

        m_playerCam.position = Vector3Add(m_currentPos, m_camOffset);
        m_playerCam.target = m_currentPos;
        m_playerCam.up = {0.0f, 1.0f, 0.0f};
        m_playerCam.fovy = m_FOV;
        m_playerCam.projection = CAMERA_PERSPECTIVE;

        m_playerMesh = GenMeshSphere(1.0f, 16, 16);
        m_playerModel = LoadModelFromMesh(m_playerMesh);
    }

    void PlayerController::Update(const float deltaTime) {
        if (m_movementController->move(deltaTime, m_currentPos)) {
            m_playerCam.target = m_currentPos;
            m_playerCam.position = Vector3Add(m_currentPos, m_camOffset);

            std::cout << "Moved: " <<
                    "[x: " << m_currentPos.x <<
                    ", y: " << m_currentPos.y <<
                    ", z: " << m_currentPos.z
                    << "]" << std::endl;
        }
    }

    void PlayerController::Draw(void) const {
        DrawModelEx(m_playerModel, m_currentPos, {0.0f, 0.0f, 1.0f}, 90.0f, {1.8f, 0.8f, 1.0f}, RED);
    }
}
