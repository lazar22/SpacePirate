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

        const auto &spec = path.at("specification");
        m_stats.radius = spec.at("radius");
        m_stats.surfaceGravity = spec.at("surface_gravity");
        m_stats.spinSpeed = spec.at("spin_speed");
        m_stats.tiltX = spec.value("tilt_x", 0.0f);
        m_stats.tiltZ = spec.value("tilt_z", 0.0f);
        m_stats.isStatic = spec.at("is_static");
        m_stats.doseOrbit = spec.at("dose_orbit");

        m_model.Load3DModel(path.at("model_path"), m_stats.radius * 2.0f);

        const BoundingBox box = GetModelBoundingBox(m_model.GetModel());
        m_center = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);

        if (spec.value("center_on_ring", false)) {
            FindRingCenter(m_model.GetModel(), m_center);
        }

        return true;
    }

    void CelestialBodyManager::RotateAroundItself(const float deltaTime) {
        m_rotation.y = std::fmod(m_rotation.y + m_stats.spinSpeed * DEG2RAD * deltaTime, 2.0f * PI);

        const Matrix tilt = MatrixMultiply(MatrixRotateX(m_stats.tiltX * DEG2RAD),
                                           MatrixRotateZ(m_stats.tiltZ * DEG2RAD));
        m_spinAxis = Vector3Transform({0.0f, 1.0f, 0.0f}, tilt);

        m_model.SetTransform(MatrixMultiply(
            MatrixTranslate(-m_center.x, -m_center.y, -m_center.z),
            MatrixRotate(m_spinAxis, m_rotation.y)));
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

    bool CelestialBodyManager::FindRingCenter(const Model &model, Vector3 &result) {
        float best = 0.0f;

        for (int i = 0; i < model.meshCount; i++) {
            const Mesh &mesh = model.meshes[i];
            const int count = mesh.vertexCount;
            if (count < 3) continue;

            auto vertex = [&](int v) {
                const float *p = &mesh.vertices[v * 3];
                return Vector3{p[0], p[1], p[2]};
            };

            Vector3 c{};
            for (int v = 0; v < count; v++) c = Vector3Add(c, Vector3Scale(vertex(v), 1.0f / count));

            float xx = 0, yy = 0, zz = 0, xy = 0, xz = 0, yz = 0;
            for (int v = 0; v < count; v++) {
                const Vector3 d = Vector3Subtract(vertex(v), c);
                xx += d.x * d.x / count;
                yy += d.y * d.y / count;
                zz += d.z * d.z / count;
                xy += d.x * d.y / count;
                xz += d.x * d.z / count;
                yz += d.y * d.z / count;
            }
            const float size = xx + yy + zz;
            if (size <= best) continue;

            Vector3 n{0.3f, 1.0f, 0.2f};
            for (int k = 0; k < 100; k++) {
                n = Vector3Normalize({
                    (size - xx) * n.x - xy * n.y - xz * n.z,
                    -xy * n.x + (size - yy) * n.y - yz * n.z,
                    -xz * n.x - yz * n.y + (size - zz) * n.z
                });
            }
            const float thickness = n.x * (xx * n.x + xy * n.y + xz * n.z)
                                    + n.y * (xy * n.x + yy * n.y + yz * n.z)
                                    + n.z * (xz * n.x + yz * n.y + zz * n.z);

            if (thickness / size < 0.001f) {
                best = size;
                result = c;
            }
        }

        return best > 0.0f;
    }
}
