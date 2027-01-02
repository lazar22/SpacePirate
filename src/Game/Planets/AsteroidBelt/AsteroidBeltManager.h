//
// Created by roksa on 2027-01-02.
//

#ifndef SPACEPIRATE_ASTEROIDBELTMANAGER_H
#define SPACEPIRATE_ASTEROIDBELTMANAGER_H

#include <cmath>
#include <string>
#include <vector>
#include <nlohmann/json_fwd.hpp>
#include "raylib.h"

namespace Game::SpacePirate {
    struct AsteroidHit {
        bool touched{false};
        float speed{0.0f}; // closing speed
        float mass{0.0f}; // 1.0 = a rock of size 60
    };

    inline AsteroidHit Stronger(const AsteroidHit &a, const AsteroidHit &b) {
        if (!a.touched) return b;
        if (!b.touched) return a;
        return a.speed * std::sqrt(a.mass) >= b.speed * std::sqrt(b.mass) ? a : b;
    }

    class AsteroidBeltManager {
    public:
        AsteroidBeltManager() = default;

        ~AsteroidBeltManager();

        AsteroidBeltManager(const AsteroidBeltManager &) = delete;

        AsteroidBeltManager &operator=(const AsteroidBeltManager &) = delete;

        bool Load(const nlohmann::json &data, const Shader &shader);

        void Draw(const Camera3D &cam, Vector3 center, float time, const Model &simpleRock) const;

        AsteroidHit ResolveCollision(Vector3 center, float time, Vector3 &pos, float radius,
                                     Vector3 &velocity, Vector3 shipVelocity) const;

        const std::string &GetParentID() const { return m_parentID; }

    private:
        struct Asteroid {
            float radius, angle, height, size, spin;
            Vector3 axis;
            int type;
        };

        float angularSpeed(float orbitRadius) const;

        std::string m_parentID;
        Color m_color{WHITE};
        std::vector<Model> m_models;
        std::vector<Asteroid> m_rocks;
        float m_lodPixels{8.0f}, m_nearDistance{8000.0f}, m_orbitSpeed{1.0f};
        float m_inner{0}, m_outer{0}, m_maxSize{0};
    };
}

#endif //SPACEPIRATE_ASTEROIDBELTMANAGER_H
