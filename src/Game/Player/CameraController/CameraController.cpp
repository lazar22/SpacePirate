//
// Created by roksa on 2026-12-23.
//

#include "CameraController.h"

#include <algorithm>
#include <cmath>

#include "raymath.h"

namespace Game::SpacePirate {
    CameraController::CameraController(const Vector3 startPlayerPos) {
        m_camera.position = Vector3Add(startPlayerPos, m_camOffset);
        m_camera.target = startPlayerPos;
        m_camera.up = {0.0f, 1.0f, 0.0f};
        m_camera.fovy = m_FOV;
        m_camera.projection = CAMERA_PERSPECTIVE;
    }

    void CameraController::calculateCamera(const float currentSpeed,
                                           const Vector3 playerPos,
                                           const Matrix &shipRotation,
                                           const float deltaTime) {
        const Vector3 backDir = Vector3Normalize(m_camOffset);
        const Vector3 dynamicalOffset = Vector3Add(m_camOffset, Vector3Scale(backDir, currentSpeed * m_speedLagFactor));

        const Vector3 rotatedOffset = Vector3Transform(dynamicalOffset, shipRotation);
        const Vector3 desiredPos = Vector3Add(playerPos, rotatedOffset);

        const float alpha = 1.0f - std::exp(-m_baseCatchUpRate * deltaTime);
        m_camera.position = Vector3Lerp(m_camera.position, desiredPos, alpha);

        const float targetFov = std::clamp(m_FOV + (currentSpeed * m_fovSpeedFactor), m_FOV, m_FOV + 15.0f);
        m_camera.fovy = targetFov;
        m_camera.target = playerPos;
    }
}
