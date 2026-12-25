//
// Created by roksa on 2026-12-25.
//

#include "SolarSystemManager.h"

#include <iostream>

#include "GameEngine/JSONReader/JsonReader.h"

namespace Game::SpacePirate {
    void SolarSystemManager::Update(const float deltaTime) {
        for (auto &planet: m_bodies) {
            planet.first->Update(deltaTime, {0, 0, 0});
        }
    }

    void SolarSystemManager::Draw(void) {
        for (auto &planet: m_bodies) {
            const Vector3 pos = {planet.second.x, planet.second.y, planet.second.z};
            planet.first->Draw(pos);
        }
    }

    Vector3 SolarSystemManager::GravityAt(Vector3 point, const CelestialBodyManager *ignore) const {
        return Vector3{0.0f, 0.0f, 0.0f};
    }

    bool SolarSystemManager::Load(const nlohmann::json &path) {
        if (path.contains("planets_positions") && path["planets_positions"].is_array()) {
            for (const auto &planet: path["planets_positions"]) {
                std::string planetIdSolar = planet["id"];
                std::string planetPath = planet["planet"];
                const auto planetSpec =
                        GameEngine::SpacePirate::LoadJsonFile(planetPath.c_str());

                if (planetSpec) {
                    std::string planetId = planetSpec.value()["id"];
                    if (planetIdSolar == planetId) {
                        auto body = std::make_unique<CelestialBodyManager>();
                        body->Load(planetSpec.value());

                        Coordinates tempCor;
                        tempCor.x = planet["position"]["x"];
                        tempCor.y = planet["position"]["y"];
                        tempCor.z = planet["position"]["z"];

                        m_bodies.emplace_back(std::move(body), tempCor);
                    }
                } else {
                    std::cerr << "Failed to load planet: " << planetPath << std::endl;
                }
            }
        }

        return true;
    }
}
