//
// Created by roksa on 2026-12-23.
//

#ifndef SPACEPIRATE_CAMERACONTROLLER_H
#define SPACEPIRATE_CAMERACONTROLLER_H
#include "raylib.h"

namespace Game::SpacePirate {
    class CameraController {
    public:
        CameraController(Vector3 startPlayerPos, float shipBaseSpeed);

        [[nodiscard]] Camera3D GetCamera(const float currentSpeed, const Vector3 playerPos,
                                         const Matrix &shipRotation,
                                         const float deltaTime) {
            calculateCamera(currentSpeed, playerPos, shipRotation, deltaTime);
            return m_camera;
        };

    private:
        void calculateCamera(float currentSpeed, Vector3 playerPos, const Matrix &shipRotation, float deltaTime);

        static constexpr Vector3 CAM_OFFSET{0.0f, 2.8f, -6.9f};
        static constexpr float BASE_FOV{60.0f};
        static constexpr float FOV_AT_BASE_SPEED{10.0f}; // extra degrees
        static constexpr float MAX_EXTRA_FOV{15.0f};
        static constexpr float PULL_AT_BASE_SPEED{2.5f}; // extra distance
        static constexpr float SURGE_DISTANCE{17.5f}; // boost surge strength
        static constexpr float FAST_RESPONSE{6.0f};
        static constexpr float SLOW_RESPONSE{1.5f};
        static constexpr float TURN_CATCH_UP{3.0f};

        Camera3D m_camera{};
        Vector3 m_currentOffset{CAM_OFFSET};
        float m_baseSpeed;
        float m_fast{1.0f}; // speed ratio, reacts quickly
        float m_slow{1.0f}; // speed ratio, reacts slowly
    };
}

#endif //SPACEPIRATE_CAMERACONTROLLER_H
