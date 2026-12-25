//
// Created by roksa on 2026-12-25.
//

#include "SolarSystemManager.h"

#include <iostream>

#include "GameEngine/JSONReader/JsonReader.h"

namespace Game::SpacePirate {
    void SolarSystemManager::Update(const float deltaTime) {
        for (auto &planet: m_bodies) {
            planet->UpdateOrbit(deltaTime);
            planet->Update(deltaTime, {0, 0, 0});
        }
    }

    void SolarSystemManager::Draw(void) {
        for (auto &planet: m_bodies) {
            planet->Draw(planet->GetPosition());
        }
    }

    Vector3 SolarSystemManager::GravityAt(Vector3 point, const CelestialBodyManager *ignore) const {
        return Vector3{0.0f, 0.0f, 0.0f};
    }

    bool SolarSystemManager::Load(const nlohmann::json &path) {
        constexpr float earthYear = 3600.0f, earthOrbit = 40000.0f;
        std::unordered_map<std::string, CelestialBodyManager *> byId;

        for (const auto &entry: path.at("planets_positions")) {
            const std::string file = entry.at("planet");
            const auto spec = GameEngine::SpacePirate::LoadJsonFile(file.c_str());
            if (!spec) return false;

            auto body = std::make_unique<CelestialBodyManager>();
            body->Load(*spec);

            if (entry.contains("orbit")) {
                const auto &o = entry["orbit"];
                const float r = o.at("radius");
                const float period = o.value("period", earthYear * std::pow(r / earthOrbit, 1.5f));
                body->SetOrbit(byId.at(o.at("parent")), r, o.value("eccentricity", 0.0f),
                               period, o.value("start_angle", 0.0f));
            } else {
                const auto &p = entry.at("position");
                body->SetPosition({p.at("x"), p.at("y"), p.at("z")});
            }

            byId[entry.at("id")] = body.get();
            m_bodies.push_back(std::move(body));
        }

        return true;
    }

#if defined(_DEBUG) || !defined(NDEBUG)
    void SolarSystemManager::GetCoordinates(const std::string &planetID, Vector3 &out) const {
        for (auto &planet: m_bodies) {
            if (planet->GetID() == planetID) {
                out = planet->GetPosition();
                return;
            }
        }
    }
#endif
}
