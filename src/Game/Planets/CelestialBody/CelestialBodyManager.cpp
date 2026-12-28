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
        m_stats.tune = path["specification"].value("tune", false);

        const BoundingBox box = GetModelBoundingBox(m_model.GetModel());
        m_center = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);

        float sphere = 0.0f;
        if (FindPlanetCenter(m_model.GetModel(), m_center, sphere)) {
            m_bodyRadius = sphere * m_model.GetScale();
        } else {
            m_bodyRadius = m_stats.radius;
            TraceLog(LOG_WARNING, "No sphere found, using bounding box center");
        }

        return true;
    }

    void CelestialBodyManager::RotateAroundItself(const float deltaTime) {
#if defined(_DEBUG) || !defined(NDEBUG)
        if (m_stats.tune) {
            // I/K and J/L adjust the tilt
            const float step = 20.0f * deltaTime;
            if (IsKeyDown(KEY_I)) m_stats.tiltX += step;
            if (IsKeyDown(KEY_K)) m_stats.tiltX -= step;
            if (IsKeyDown(KEY_J)) m_stats.tiltZ += step;
            if (IsKeyDown(KEY_L)) m_stats.tiltZ -= step;
            if (IsKeyPressed(KEY_P))
                TraceLog(LOG_INFO, "tilt_x: %.1f, tilt_z: %.1f", m_stats.tiltX, m_stats.tiltZ);
        }
#endif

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

    bool CelestialBodyManager::FindPlanetCenter(const Model &model, Vector3 &result, float &outRadius) {
        float bestRadius = 0.0f;

        for (int i = 0; i < model.meshCount; i++) {
            const Mesh &mesh = model.meshes[i];
            const int count = mesh.vertexCount;
            if (count < 20) continue;

            auto vertex = [&](int v) {
                const float *p = &mesh.vertices[v * 3];
                return Vector3{p[0], p[1], p[2]};
            };

            Vector3 mean{};
            for (int v = 0; v < count; v++) mean = Vector3Add(mean, Vector3Scale(vertex(v), 1.0f / count));

            Vector3 a{}, b{}, c{}, rhs{};
            for (int v = 0; v < count; v++) {
                const Vector3 d = Vector3Subtract(vertex(v), mean);
                a = Vector3Add(a, Vector3Scale(d, d.x / count));
                b = Vector3Add(b, Vector3Scale(d, d.y / count));
                c = Vector3Add(c, Vector3Scale(d, d.z / count));
                rhs = Vector3Add(rhs, Vector3Scale(d, 0.5f * Vector3LengthSqr(d) / count));
            }

            const float spread = a.x + b.y + c.z;
            const float det = Vector3DotProduct(a, Vector3CrossProduct(b, c));
            const float average = spread / 3.0f;
            if (det <= 0.02f * average * average * average) continue; // flat, such as a ring

            const Vector3 offset = Vector3Scale({
                                                    Vector3DotProduct(rhs, Vector3CrossProduct(b, c)),
                                                    Vector3DotProduct(a, Vector3CrossProduct(rhs, c)),
                                                    Vector3DotProduct(a, Vector3CrossProduct(b, rhs))
                                                }, 1.0f / det);

            const Vector3 center = Vector3Add(mean, offset);
            const float radius = std::sqrt(Vector3LengthSqr(offset) + spread);

            float error = 0.0f;
            for (int v = 0; v < count; v++) {
                const float diff = Vector3Distance(vertex(v), center) / radius - 1.0f;
                error += diff * diff / count;
            }

            if (std::sqrt(error) < 0.05f && radius > bestRadius) {
                bestRadius = radius;
                result = center;
            }
        }

        outRadius = bestRadius;
        return bestRadius > 0.0f;
    }
}
