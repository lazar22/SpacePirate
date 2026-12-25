//
// Created by roksa on 2026-12-25.
//

#include "CelestialBodyManager.h"

#include <nlohmann/json.hpp>
#include <cmath>

#include "raymath.h"

namespace Game::SpacePirate {
    void CelestialBodyManager::Update(const float deltaTime, Vector3 acceleration) {
        (void) acceleration;

        RotateAroundItself(deltaTime);
    }

    void CelestialBodyManager::Draw(const Vector3 pos) {
        DrawModel(m_model.GetModel(), pos, m_model.GetScale(), WHITE);
    }

    float CelestialBodyManager::Mu() const {
        return m_stats.surfaceGravity * m_stats.radius * m_stats.radius;
    }

    bool CelestialBodyManager::Load(const nlohmann::json &path) {
        if (path.contains("specification") && path["specification"].is_object()) {
            m_stats.radius = path["specification"]["radius"];
            m_stats.surfaceGravity = path["specification"]["surface_gravity"];
            m_stats.spinSpeed = path["specification"]["spin_speed"];
            m_stats.isStatic = path["specification"]["is_static"];
            m_stats.doseOrbit = path["specification"]["dose_orbit"];
        }


        m_model.Load3DModel(path["model_path"], m_stats.radius * 2.0f);

        return true;
    }

    void CelestialBodyManager::RotateAroundItself(const float deltaTime) {
        m_rotation.y = std::fmod(m_rotation.y + m_stats.spinSpeed * DEG2RAD * deltaTime, 2.0f * PI);
        m_model.SetTransform(MatrixRotateY(m_rotation.y));
    }
}
