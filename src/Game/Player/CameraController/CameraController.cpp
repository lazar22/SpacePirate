//
// Created by roksa on 2026-12-23.
//

#include "CameraController.h"

#include <algorithm>
#include <cmath>

#include "raymath.h"

namespace Game::SpacePirate {
    static float Smooth(const float rate, const float dt) {
        return 1.0f - std::exp(-rate * dt);
    }

    CameraController::CameraController(const Vector3 startPlayerPos, const float shipBaseSpeed) :m_baseSpeed(
        std::max(shipBaseSpeed, 1.0f)) {
        m_camera.position = Vector3Add(startPlayerPos, CAM_OFFSET);
        m_camera.target = startPlayerPos;
        m_camera.up = {0.0f, 1.0f, 0.0f};
        m_camera.fovy = BASE_FOV;
        m_camera.projection = CAMERA_PERSPECTIVE;
    }

    void CameraController::calculateCamera(const float currentSpeed,
                                           const Vector3 playerPos,
                                           const Matrix &shipRotation,
                                           const float deltaTime) {
        const float ratio = currentSpeed / m_baseSpeed;
        m_fast = Lerp(m_fast, ratio, Smooth(FAST_RESPONSE, deltaTime));
        m_slow = Lerp(m_slow, ratio, Smooth(SLOW_RESPONSE, deltaTime));

        const float pullBack = m_slow * PULL_AT_BASE_SPEED + (m_fast - m_slow) * SURGE_DISTANCE;
        const Vector3 offset = Vector3Add(CAM_OFFSET,
                                          Vector3Scale(Vector3Normalize(CAM_OFFSET), pullBack));

        m_currentOffset = Vector3Lerp(m_currentOffset, Vector3Transform(offset, shipRotation),
                                      Smooth(TURN_CATCH_UP, deltaTime));

        m_camera.position = Vector3Add(playerPos, m_currentOffset);
        m_camera.target = playerPos;
        m_camera.fovy = BASE_FOV + std::clamp(m_fast * FOV_AT_BASE_SPEED, 0.0f, MAX_EXTRA_FOV);
    }
}
