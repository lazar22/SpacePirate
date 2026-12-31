//
// Created by roksa on 2026-12-25.
//

#include "SolarSystemManager.h"

#include <iostream>

#include "raymath.h"
#include "rlgl.h"
#include "GameEngine/JSONReader/JsonReader.h"

namespace Game::SpacePirate {
    void SolarSystemManager::Update(const float deltaTime) {
        for (auto &planet: m_bodies) {
            planet->UpdateOrbit(deltaTime);
            planet->Update(deltaTime, {0, 0, 0});
        }
    }

    void SolarSystemManager::Draw(const Camera3D &cam) {
        if (m_sun) {
            const Vector3 sun = m_sun->GetPosition();
            SetShaderValue(m_lit, GetShaderLocation(m_lit, "sunPos"), &sun, SHADER_UNIFORM_VEC3);
        }

        for (auto &planet: m_bodies) {
            planet->Draw(planet->GetPosition());
        }

        if (m_sun) {
            rlDrawRenderBatchActive();
            rlDisableDepthMask();
            BeginBlendMode(BLEND_ADDITIVE);

            const Vector3 sun = m_sun->GetPosition();
            const float r = m_sun->GetRadius();
            const float edge = r / (m_glowSize * 0.5f);
            const float time = (float) GetTime();
            SetShaderValue(m_glowShader, GetShaderLocation(m_glowShader, "edge"), &edge, SHADER_UNIFORM_FLOAT);
            SetShaderValue(m_glowShader, GetShaderLocation(m_glowShader, "time"), &time, SHADER_UNIFORM_FLOAT);

            const float fade = Clamp((Vector3Distance(cam.position, sun) - r) / (4.0f * r), 0.15f, 1.0f);

            BeginShaderMode(m_glowShader);
            DrawBillboard(cam, m_glow, sun, m_glowSize, Fade(m_glowColor, fade));

            EndShaderMode();
            EndBlendMode();
            rlEnableDepthMask();
        }
    }

    Vector3 SolarSystemManager::GravityAt(const Vector3 point) const {
        constexpr float rangeFactor = 5.0f; // Planet Gravity Reach (in planet radi)
        constexpr float gravityScale = 20.0f;

        Vector3 total{};

        for (const auto &planet: m_bodies) {
            const Vector3 to = Vector3Subtract(planet->GetPosition(), point);
            const float range = planet->GetBodyRadius() * rangeFactor;
            const float altitude = Vector3Length(to) - planet->GetBodyRadius();

            if (altitude >= range) {
                continue;
            }

            const float t = 1.0f - Clamp(altitude / range, 0.0f, 1.0f);
            const float pull = planet->GetSurfaceGravity() * gravityScale * t * t;
            total = Vector3Add(total, Vector3Scale(Vector3Normalize(to), pull));
        }

        return total;
    }

    void SolarSystemManager::ResolveCollision(Vector3 &pos, const float radius, Vector3 &velocity) const {
        for (const auto &planet: m_bodies) {
            const Vector3 away = Vector3Subtract(pos, planet->GetPosition());
            const float minDist = planet->GetBodyRadius() + radius;

            if (Vector3Length(away) >= minDist) {
                continue;
            }

            const Vector3 n = Vector3Normalize(away);
            pos = Vector3Add(planet->GetPosition(), Vector3Scale(n, minDist));

            const float into = Vector3DotProduct(velocity, n);
            if (into < 0.0f) {
                velocity = Vector3Subtract(velocity, Vector3Scale(n, into));
            }
        }
    }

    CelestialBodyManager *SolarSystemManager::LookedAtBody(const Vector3 point, const Vector3 look,
                                                           const float maxRadii) const {
        CelestialBodyManager *best = nullptr;
        float bestScore = INFINITY;
        for (const auto &planet: m_bodies) {
            const Vector3 to = Vector3Subtract(planet->GetPosition(), point);
            const float dist = Vector3Length(to), radius = planet->GetBodyRadius();
            if (dist > radius * maxRadii) continue;

            // angle between your nose and the edge of the planet
            const float score = std::acos(Clamp(Vector3DotProduct(Vector3Normalize(to), look), -1.0f, 1.0f))
                                - std::asin(Clamp(radius / dist, 0.0f, 1.0f));
            if (score < bestScore) {
                bestScore = score;
                best = planet.get();
            }
        }
        return best;
    }

    bool SolarSystemManager::BeginLoad(const nlohmann::json &path) {
        loadShaders(path);
        return true;
    }

    bool SolarSystemManager::LoadBody(const nlohmann::json &entry) {
        constexpr float earthYear = 3600.0f, earthOrbit = 40000.0f;

        const std::string file = entry.at("planet");
        const auto spec = GameEngine::SpacePirate::LoadJsonFile(file.c_str());
        if (!spec) return false;

        auto body = std::make_unique<CelestialBodyManager>();
        body->Load(*spec);

        if (spec->at("specification").value("emissive", false)) m_sun = body.get();
        else body->SetShader(m_lit);

        if (entry.contains("orbit")) {
            const auto &o = entry["orbit"];
            const float r = o.at("radius");
            const float period = o.value("period", earthYear * std::pow(r / earthOrbit, 1.5f));
            body->SetOrbit(m_byId.at(o.at("parent")), r, o.value("eccentricity", 0.0f),
                           period, o.value("start_angle", 0.0f));
        } else {
            const auto &p = entry.at("position");
            body->SetPosition({p.at("x"), p.at("y"), p.at("z")});
        }

        m_byId[entry.at("id")] = body.get();
        m_bodies.push_back(std::move(body));
        return true;
    }

    void SolarSystemManager::loadShaders(const nlohmann::json &shaders) {
        const auto star = shaders.value("star", nlohmann::json::object());
        const auto light = star.value("light_color", std::vector<int>{255, 255, 255});
        const auto glow = star.value("glow_color", std::vector<int>{255, 170, 60});

        m_glowSize = star.value("glow_size", 12000.0f);
        m_glowColor = {
            static_cast<unsigned char>(glow.at(0)),
            static_cast<unsigned char>(glow.at(1)),
            static_cast<unsigned char>(glow.at(2)),
            255
        };

        m_lit = LoadShader("shaders/lit.vs", "shaders/lit.fs");
        m_glowShader = LoadShader(nullptr, "shaders/glow.fs");

        m_lit.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(m_lit, "matModel");

        const Vector3 lightColor{light.at(0) / 255.0f, light.at(1) / 255.0f, light.at(2) / 255.0f};
        const float ambient = star.value("ambient", 0.08f);
        SetShaderValue(m_lit, GetShaderLocation(m_lit, "lightColor"), &lightColor, SHADER_UNIFORM_VEC3);
        SetShaderValue(m_lit, GetShaderLocation(m_lit, "ambient"), &ambient, SHADER_UNIFORM_FLOAT);

        Image img = GenImageGradientRadial(256, 256, 0.0f, WHITE, {255, 255, 255, 0});
        m_glow = LoadTextureFromImage(img);
        UnloadImage(img);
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
