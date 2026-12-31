//
// Created by roksa on 2026-12-25.
//

#ifndef SPACEPIRATE_SOLARSYSTEMMANAGER_H
#define SPACEPIRATE_SOLARSYSTEMMANAGER_H

#include <Game/Planets/CelestialBody/CelestialBodyManager.h>

#include <memory>
#include <vector>
#include <nlohmann/json.hpp>

#include "raylib.h"

namespace Game::SpacePirate {
    struct Coordinates {
        float x{0};
        float y{0};
        float z{0};
    };

    class SolarSystemManager {
    public:
        void Update(float deltaTime);

        void Draw(const Camera3D &cam);

        bool BeginLoad(const nlohmann::json &path);

        bool LoadBody(const nlohmann::json &entry);

        Vector3 GravityAt(Vector3 point) const;

        void ResolveCollision(Vector3 &pos, float radius, Vector3 &velocity) const;

        CelestialBodyManager *LookedAtBody(const Vector3 point, const Vector3 look,
                                           const float maxRadii) const;

#if defined(_DEBUG) || !defined(NDEBUG)
        void GetCoordinates(const std::string &planetID, Vector3 &out) const;
#endif

    private:
        void loadShaders(const nlohmann::json &shaders);

    private:
        Shader m_lit{};
        Shader m_glowShader{};

        Texture2D m_glow{};

        Color m_glowColor{WHITE};
        float m_glowSize{12000.0f};

        const CelestialBodyManager *m_sun{nullptr};

        std::unordered_map<std::string, CelestialBodyManager *> m_byId;
        std::vector<std::unique_ptr<CelestialBodyManager> > m_bodies;
    };
}

#endif //SPACEPIRATE_SOLARSYSTEMMANAGER_H
