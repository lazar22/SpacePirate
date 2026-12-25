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
        bool isStatic{false}; // Attract oder body's but it doesn't move itself
        bool doseOrbit{false};
    };

    class CelestialBodyManager {
    public:
        void Update(float deltaTime, Vector3 acceleration);

        void Draw(Vector3 pos);

        float Mu() const;

        bool Load(const nlohmann::json &path);

    private:
        void RotateAroundItself(float deltaTime);

    private:
        BodyStats m_stats;

        Vector3 m_position{};
        Vector3 m_rotation{};
        Vector3 m_velocity{};

        GameEngine::SpacePirate::ModelLoader m_model{};
    };
}

#endif //SPACEPIRATE_CELESTIALBODYMANAGER_H
