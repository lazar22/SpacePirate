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

        void Draw(void);

        Vector3 GravityAt(Vector3 point, const CelestialBodyManager *ignore = nullptr) const;

        bool Load(const nlohmann::json &path);

    private:
        std::vector<std::pair<std::unique_ptr<CelestialBodyManager>, Coordinates> > m_bodies;
    };
}

#endif //SPACEPIRATE_SOLARSYSTEMMANAGER_H
