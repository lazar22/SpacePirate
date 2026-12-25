//
// Created by roksa on 2026-12-25.
//

#include "CelestialBodyManager.h"

#include <nlohmann/json.hpp>

namespace Game::SpacePirate {
    void CelestialBodyManager::Update(float deltaTime, Vector3 acceleration) {
        (void) deltaTime;
        (void) acceleration;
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
}
