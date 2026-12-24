//
// Created by roksa on 2026-12-23.
//

#ifndef SPACEPIRATE_CAMERACONTROLLER_H
#define SPACEPIRATE_CAMERACONTROLLER_H
#include "raylib.h"

namespace Game::SpacePirate {
    class CameraController {
    public:
        CameraController(Vector3 startPlayerPos);

        [[nodiscard]] Camera3D GetCamera(const float currentSpeed, const Vector3 playerPos,
                                         const Matrix &shipRotation,
                                         const float deltaTime) {
            calculateCamera(currentSpeed, playerPos, shipRotation, deltaTime);
            return m_camera;
        };

    private:
        void calculateCamera(float currentSpeed, Vector3 playerPos, const Matrix &shipRotation, float deltaTime);

        Camera3D m_camera;
        Vector3 m_camOffset = {0.0f, 2.8f, -6.9f};

        const float m_speedLagFactor{0.08f};
        const float m_baseCatchUpRate = 7.0f;
        const float m_fovSpeedFactor{0.15f};
        float m_FOV{60.0f};
    };
}

#endif //SPACEPIRATE_CAMERACONTROLLER_H
