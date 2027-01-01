//
// Created by roksa on 2027-01-01.
//

#ifndef SPACEPIRATE_SPACESTATION_H
#define SPACEPIRATE_SPACESTATION_H

#include <string>
#include <algorithm>
#include <nlohmann/json.hpp>
#include "raylib.h"
#include "raymath.h"
#include "Game/Planets/SolarSystem/SolarSystemManager.h"

namespace Game::SpacePirate {
    class SpaceStation {
    public:
        SpaceStation(void) = default;

        SpaceStation(const SpaceStation &) = delete;

        SpaceStation &operator=(const SpaceStation &) = delete;

        ~SpaceStation(void) { if (m_loaded) UnloadModel(m_model); }

    public:
        void Load(const nlohmann::json &cfg);

        void Update(const SolarSystemManager &solarSystem);

        void Draw(void) const;

        bool InRange(const Vector3 &pos) const;

        Vector3 Delta(void) const { return m_delta; }

    private:
        Model m_model;

        Vector3 m_offset{};
        Vector3 m_position{};
        Vector3 m_center{};
        Vector3 m_delta{};

        std::string m_parent;

        float m_scale{1.0f};
        float m_range{0.0f};

        bool m_loaded{false};
        bool m_placed{false};
    };
}

#endif //SPACEPIRATE_SPACESTATION_H
