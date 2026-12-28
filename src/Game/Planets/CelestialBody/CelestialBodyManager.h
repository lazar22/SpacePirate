//
// Created by roksa on 2026-12-25.
//

#ifndef SPACEPIRATE_CELESTIALBODYMANAGER_H
#define SPACEPIRATE_CELESTIALBODYMANAGER_H

#include <nlohmann/json_fwd.hpp>
#include "raylib.h"
#include "GameEngine/ModelLoader/ModelLoader.h"

namespace Game::SpacePirate {
    struct BodyStats {
        float radius{0};
        float surfaceGravity{0};
        float spinSpeed{0};
        float tiltX{0};
        float tiltZ{0};
        bool isStatic{false}; // Attract oder body's but it doesn't move itself
        bool doseOrbit{false};
        bool tune{false};
    };

    class CelestialBodyManager {
    public:
        void Update(float deltaTime, Vector3 acceleration);

        void Draw(Vector3 pos);

        float Mu() const;

        bool Load(const nlohmann::json &path);

        void SetPosition(const Vector3 position) { m_position = position; }

        Vector3 GetPosition() const { return m_position; }

        void SetOrbit(const CelestialBodyManager *parent, float radius, float ecc, float period, float startDeg);

        void UpdateOrbit(float deltaTime);

        void SetShader(const Shader &shader) const { m_model.SetShader(shader); }

#if defined(_DEBUG) || !defined(NDEBUG)
        std::string GetID(void) const { return m_statsID; }
#endif

        float GetRadius(void) const { return m_stats.radius; }

        float GetBodyRadius(void) const { return m_bodyRadius; }

        float GetSurfaceGravity(void) const { return m_stats.surfaceGravity; }

    private:
        void RotateAroundItself(float deltaTime);

        static bool FindPlanetCenter(const Model &model, Vector3 &result, float &outRadius);

    private:
        BodyStats m_stats;

        Vector3 m_position{};
        Vector3 m_rotation{};
        Vector3 m_velocity{};
        Vector3 m_center{};

        Vector3 m_spinAxis{};

        const CelestialBodyManager *m_parent{nullptr};
        float m_orbitRadius{0.0f};
        float m_orbitEcc{0.0f};
        float m_orbitPeriod{0.0f};
        float m_orbitMeanAnomaly{0.0f};
        float m_bodyRadius{0.0f};

        GameEngine::SpacePirate::ModelLoader m_model{};

#if defined(_DEBUG) || !defined(NDEBUG)
        std::string m_statsID{};
#endif
    };
}

#endif //SPACEPIRATE_CELESTIALBODYMANAGER_H
