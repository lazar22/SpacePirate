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

#if defined(_DEBUG) || !defined(NDEBUG)
        const float halfLength = std::max(m_stats.radius * 3.0f, 50.0f);
        const Vector3 startPos = Vector3Add(pos, Vector3Scale(m_spinAxis, -halfLength));
        const Vector3 endPos = Vector3Add(pos, Vector3Scale(m_spinAxis, halfLength));
        DrawLine3D(startPos, endPos, RED);
#endif
    }

    float CelestialBodyManager::Mu() const {
        return m_stats.surfaceGravity * m_stats.radius * m_stats.radius;
    }

    bool CelestialBodyManager::Load(const nlohmann::json &path) {
#if defined(_DEBUG) || !defined(NDEBUG)
        m_statsID = path["id"];
#endif

        if (path.contains("specification") && path["specification"].is_object()) {
            m_stats.radius = path["specification"]["radius"];
            m_stats.surfaceGravity = path["specification"]["surface_gravity"];
            m_stats.spinSpeed = path["specification"]["spin_speed"];
            m_stats.tiltX = path["specification"].value("tilt_x", 0.0f);
            m_stats.tiltZ = path["specification"].value("tilt_z", 0.0f);
            m_stats.isStatic = path["specification"]["is_static"];
            m_stats.doseOrbit = path["specification"]["dose_orbit"];
        }


        m_model.Load3DModel(path["model_path"], m_stats.radius * 2.0f);

        return true;
    }

    void CelestialBodyManager::RotateAroundItself(const float deltaTime) {
        m_rotation.y = std::fmod(m_rotation.y + m_stats.spinSpeed * DEG2RAD * deltaTime, 2.0f * PI);

        const Matrix tilt = MatrixMultiply(MatrixRotateX(m_stats.tiltX * DEG2RAD),
                                           MatrixRotateZ(m_stats.tiltZ * DEG2RAD));

        m_spinAxis = Vector3Transform({0.0f, 1.0f, 0.0f}, tilt);
        m_model.SetTransform(MatrixRotate(m_spinAxis, m_rotation.y));
    }

    void CelestialBodyManager::SetOrbit(const CelestialBodyManager *parent,
                                        const float radius, const float ecc,
                                        const float period, const float startDeg) {
        m_parent = parent;
        m_orbitRadius = radius;
        m_orbitEcc = ecc;
        m_orbitPeriod = period;
        m_orbitMeanAnomaly = startDeg * DEG2RAD;
    }

    void CelestialBodyManager::UpdateOrbit(float deltaTime) {
        if (!m_parent) return;

        m_orbitMeanAnomaly = std::fmod(m_orbitMeanAnomaly + 2.0f * PI / m_orbitPeriod * deltaTime, 2.0f * PI);

        float E = m_orbitMeanAnomaly;
        for (int i = 0; i < 5; ++i) {
            E -= (E - m_orbitEcc * std::sin(E) - m_orbitMeanAnomaly) / (1.0f - m_orbitEcc * std::cos(E));
        }

        const Vector3 c = m_parent->GetPosition();
        m_position = {
            c.x + m_orbitRadius * (std::cos(E) - m_orbitEcc), c.y,
            c.z - m_orbitRadius * std::sqrt(1.0f - m_orbitEcc * m_orbitEcc) * std::sin(E)
        };
    }
}
