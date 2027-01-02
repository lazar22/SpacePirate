//
// Created by roksa on 2026-12-25.
//

#ifndef SPACEPIRATE_SOLARSYSTEMMANAGER_H
#define SPACEPIRATE_SOLARSYSTEMMANAGER_H

#include <Game/Planets/CelestialBody/CelestialBodyManager.h>
#include <Game/Planets/AsteroidBelt/AsteroidBeltManager.h>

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

        AsteroidHit ResolveCollision(Vector3 &pos, float radius, Vector3 &velocity, Vector3 shipVelocity) const;

        CelestialBodyManager *LookedAtBody(const Vector3 point, const Vector3 look,
                                           const float maxRadii) const;

        bool GetCoordinates(const std::string &planetID, Vector3 &out) const;

        void DrawMarkers(const Camera3D &cam, Vector3 shipPos) const;

        void Unload() { m_belts.clear(); }

    private:
        void DrawStars(const Camera3D &cam);

        void loadShaders(const nlohmann::json &shaders);

        void loadStars(const nlohmann::json &sky);

        void loadBelts(const nlohmann::json &belts);

        void drawBelts(const Camera3D &cam);

        struct Nebula {
            Vector3 dir;
            float size;
            Color color;
        };

    private:
        Shader m_lit{};
        Shader m_glowShader{};

        Texture2D m_glow{};
        Model m_rock{};

        Color m_glowColor{WHITE};
        float m_glowSize{12000.0f};

        float m_time{0.0f};

        const CelestialBodyManager *m_sun{nullptr};

        struct Star {
            Vector3 dir;
            Color color;
        };

        std::vector<Star> m_stars;
        std::vector<std::unique_ptr<AsteroidBeltManager> > m_belts;
        std::vector<Nebula> m_nebulae;

        std::unordered_map<std::string, CelestialBodyManager *> m_byId;
        std::vector<std::unique_ptr<CelestialBodyManager> > m_bodies;
    };
}

#endif //SPACEPIRATE_SOLARSYSTEMMANAGER_H
