//
// Created by roksa on 2026-12-25.
//

#ifndef SPACEPIRATE_SOLARSYSTEMMANAGER_H
#define SPACEPIRATE_SOLARSYSTEMMANAGER_H

#include <Game/Planets/CelestialBody/CelestialBodyManager.h>

#include <memory>
#include <vector>
#include "raylib.h"

namespace Game::SpacePirate {
    class SolarSystemManager {
    public:
        void Update(float deltaTime);

        void Draw(void);

        Vector3 GravityAt(Vector3 point, const CelestialBodyManager *ignore = nullptr) const;

    private:
        std::vector<std::unique_ptr<CelestialBodyManager> > m_bodies;
    };
}

#endif //SPACEPIRATE_SOLARSYSTEMMANAGER_H
