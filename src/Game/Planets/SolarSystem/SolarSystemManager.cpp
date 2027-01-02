//
// Created by roksa on 2026-12-25.
//

#include "SolarSystemManager.h"

#include <iostream>
#include <random>

#include "raymath.h"
#include "rlgl.h"
#include "GameEngine/JSONReader/JsonReader.h"

namespace Game::SpacePirate {
    void SolarSystemManager::Update(const float deltaTime) {
        for (auto &planet: m_bodies) {
            planet->UpdateOrbit(deltaTime);
            planet->Update(deltaTime, {0, 0, 0});
        }

        m_time += deltaTime;
    }

    void SolarSystemManager::Draw(const Camera3D &cam) {
        DrawStars(cam);

        if (m_sun) {
            const Vector3 sun = m_sun->GetPosition();
            SetShaderValue(m_lit, GetShaderLocation(m_lit, "sunPos"), &sun, SHADER_UNIFORM_VEC3);
        }

        for (auto &planet: m_bodies) {
            planet->Draw(planet->GetPosition());
        }

        drawBelts(cam);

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

    AsteroidHit SolarSystemManager::ResolveCollision(Vector3 &pos, const float radius, Vector3 &velocity,
                                                     const Vector3 shipVelocity) const {
        for (const auto &planet: m_bodies) {
            const Vector3 away = Vector3Subtract(pos, planet->GetPosition());
            const float minDist = planet->GetBodyRadius() + radius;
            if (Vector3Length(away) >= minDist) continue;

            const Vector3 n = Vector3Normalize(away);
            pos = Vector3Add(planet->GetPosition(), Vector3Scale(n, minDist));

            const float into = Vector3DotProduct(velocity, n);
            if (into < 0.0f) velocity = Vector3Subtract(velocity, Vector3Scale(n, into));
        }

        AsteroidHit strongest{};
        for (const auto &belt: m_belts) {
            const auto parent = m_byId.find(belt->GetParentID());
            if (parent == m_byId.end()) continue;
            strongest = Stronger(strongest, belt->ResolveCollision(parent->second->GetPosition(), m_time,
                                                                   pos, radius, velocity, shipVelocity));
        }

        return strongest;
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

        loadStars(path.value("sky", nlohmann::json::object()));
        loadBelts(path.value("asteroid_belts", nlohmann::json::array()));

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

    void SolarSystemManager::loadStars(const nlohmann::json &sky) {
        m_stars.clear();
        m_nebulae.clear();
        std::mt19937 rng(sky.value("seed", 1));
        std::uniform_real_distribution<float> unit(0.0f, 1.0f);

        const float share = sky.value("band_share", 0.5f);
        const float width = sky.value("band_width", 0.125f);
        const float tilt = sky.value("band_tilt", 60.0f) * DEG2RAD;

        using Palette = std::vector<std::vector<int> >;
        const auto starColors = sky.value("star_colors", Palette{{255, 255, 255}});
        const auto nebulaColors = sky.value("nebula_colors", Palette{{90, 60, 160}});

        auto direction = [&](bool band) {
            const float y = (unit(rng) * 2.0f - 1.0f) * (band ? width : 1.0f);
            const float a = unit(rng) * 2.0f * PI;
            const float h = std::sqrt(1.0f - y * y);
            return Vector3RotateByAxisAngle({h * std::cos(a), y, h * std::sin(a)}, {1, 0, 0}, tilt);
        };

        const int count = sky.value("star_count", 6000);
        for (int i = 0; i < count; ++i) {
            const bool band = unit(rng) < share;
            const Vector3 d = direction(band);
            const float k = (60.0f + unit(rng) * (band ? 100.0f : 195.0f)) / 255.0f;
            const auto &c = starColors[rng() % starColors.size()];
            m_stars.push_back({
                d, {
                    static_cast<unsigned char>(c[0] * k),
                    static_cast<unsigned char>(c[1] * k),
                    static_cast<unsigned char>(c[2] * k), 255
                }
            });
        }

        const int clouds = sky.value("nebula_count", 0);
        const auto alpha = static_cast<unsigned char>(sky.value("nebula_alpha", 18));
        for (int i = 0; i < clouds; ++i) {
            const Vector3 d = direction(true);
            const float size = 80.0f + unit(rng) * 220.0f;
            const auto &c = nebulaColors[rng() % nebulaColors.size()];
            m_nebulae.push_back({
                d, size, {
                    static_cast<unsigned char>(c[0]),
                    static_cast<unsigned char>(c[1]),
                    static_cast<unsigned char>(c[2]), alpha
                }
            });
        }
    }

    void SolarSystemManager::loadBelts(const nlohmann::json &belts) {
        if (m_rock.meshCount == 0) m_rock = LoadModelFromMesh(GenMeshSphere(1.0f, 4, 5));
        m_rock.materials[0].shader = m_lit;
        m_belts.clear();

        for (const auto &b: belts) {
            auto belt = std::make_unique<AsteroidBeltManager>();
            if (belt->Load(b, m_lit)) m_belts.push_back(std::move(belt));
        }
    }

    void SolarSystemManager::drawBelts(const Camera3D &cam) {
        for (const auto &belt: m_belts) {
            const auto parent = m_byId.find(belt->GetParentID());
            if (parent != m_byId.end()) belt->Draw(cam, parent->second->GetPosition(), m_time, m_rock);
        }
    }

    bool SolarSystemManager::GetCoordinates(const std::string &planetID, Vector3 &out) const {
        for (auto &planet: m_bodies) {
            if (planet->GetID() == planetID) {
                out = planet->GetPosition();
                return true;
            }
        }

        return false;
    }

    void SolarSystemManager::DrawMarkers(const Camera3D &cam, const Vector3 shipPos) const {
        const Vector3 forward = Vector3Normalize(Vector3Subtract(cam.target, cam.position));

        for (const auto &body: m_bodies) {
            const Vector3 pos = body->GetPosition();
            const Vector3 to = Vector3Subtract(pos, cam.position);
            const float dist = Vector3Distance(shipPos, pos);

            if (Vector3DotProduct(to, forward) <= 0) continue; // behind you
            if (body->IsMoon() && dist > 10000.0f) continue; // avoids label clutter

            const float pixels = body->GetBodyRadius() / Vector3Length(to)
                                 / std::tan(cam.fovy * 0.5f * DEG2RAD) * GetScreenHeight() * 0.5f;

            if (pixels > 8.0f) continue; // already easy to see

            const Vector2 s = GetWorldToScreen(pos, cam);
            DrawCircleLines(static_cast<int>(s.x), static_cast<int>(s.y), 6, SKYBLUE);
            DrawText(TextFormat("%s  %.0f", body->GetID().c_str(), dist),
                     static_cast<int>(s.x) + 10,
                     static_cast<int>(s.y) - 6,
                     12,
                     SKYBLUE);
        }
    }

    void SolarSystemManager::DrawStars(const Camera3D &cam) {
        rlDisableDepthMask();

        BeginBlendMode(BLEND_ADDITIVE);
        for (const auto &n: m_nebulae)
            DrawBillboard(cam, m_glow, Vector3Add(cam.position, Vector3Scale(n.dir, 500.0f)), n.size, n.color);
        EndBlendMode();

        for (const auto &s: m_stars) {
            const Vector3 p = Vector3Add(cam.position, Vector3Scale(s.dir, 500.0f));
            DrawLine3D(p, Vector3Add(p, {0, 1.0f, 0}), s.color);
        }

        rlDrawRenderBatchActive();
        rlEnableDepthMask();
    }
}
