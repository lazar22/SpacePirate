//
// Created by roksa on 2027-01-02.
//

#include "AsteroidBeltManager.h"

#include <algorithm>
#include <cmath>
#include <random>
#include <nlohmann/json.hpp>
#include "raymath.h"

namespace Game::SpacePirate {
    AsteroidBeltManager::~AsteroidBeltManager() {
        for (auto &m: m_models) UnloadModel(m);
    }

    float AsteroidBeltManager::angularSpeed(const float orbitRadius) const {
        return m_orbitSpeed * 2.0f * PI / (3600.0f * std::pow(orbitRadius / 40000.0f, 1.5f));
    }

    AsteroidBeltManager::Shape AsteroidBeltManager::BuildShape(const Model &model, const Vector3 mid,
                                                               const float norm) {
        Shape shape;

        // Keep the farthest vertex in every direction bucket
        for (int m = 0; m < model.meshCount; ++m) {
            const Mesh &mesh = model.meshes[m];
            for (int v = 0; v < mesh.vertexCount; ++v) {
                const Vector3 raw{mesh.vertices[v * 3], mesh.vertices[v * 3 + 1], mesh.vertices[v * 3 + 2]};
                const Vector3 p = Vector3Scale(Vector3Subtract(raw, mid), norm);
                const float len = Vector3Length(p);
                if (len < 0.0001f) continue;

                const int lat = std::min(static_cast<int>(std::acos(Clamp(p.y / len, -1.0f, 1.0f)) / PI * LAT),
                                         LAT - 1);
                const int lon = static_cast<int>((std::atan2(p.z, p.x) + PI) / (2.0f * PI) * LON) % LON;
                float &cell = shape.radius[lat * LON + lon];
                cell = std::max(cell, len);
                shape.max = std::max(shape.max, len);
            }
        }

        if (shape.max <= 0.0f) {
            shape.radius.fill(1.0f);
            shape.max = 1.0f;
            return shape;
        }

        // Fill empty buckets (low poly models) from their neighbours
        bool missing = true;
        while (missing) {
            missing = false;
            const auto previous = shape.radius;
            for (int lat = 0; lat < LAT; ++lat) {
                for (int lon = 0; lon < LON; ++lon) {
                    if (previous[lat * LON + lon] > 0.0f) continue;

                    const float around[] = {
                        previous[std::max(lat - 1, 0) * LON + lon],
                        previous[std::min(lat + 1, LAT - 1) * LON + lon],
                        previous[lat * LON + (lon + 1) % LON],
                        previous[lat * LON + (lon + LON - 1) % LON]
                    };
                    float sum = 0.0f;
                    int found = 0;
                    for (const float value: around) {
                        if (value > 0.0f) {
                            sum += value;
                            ++found;
                        }
                    }
                    if (found > 0) shape.radius[lat * LON + lon] = sum / found;
                    else missing = true;
                }
            }
        }
        return shape;
    }

    float AsteroidBeltManager::Shape::At(const Vector3 dir) const {
        // Blend the four nearest buckets so the surface has no steps
        const float y = std::acos(Clamp(dir.y, -1.0f, 1.0f)) / PI * LAT - 0.5f;
        const float x = (std::atan2(dir.z, dir.x) + PI) / (2.0f * PI) * LON - 0.5f;
        const int y0 = static_cast<int>(std::floor(y)), x0 = static_cast<int>(std::floor(x));

        const auto cell = [this](const int lat, const int lon) {
            return radius[std::clamp(lat, 0, LAT - 1) * LON + (lon + LON) % LON];
        };

        const float top = Lerp(cell(y0, x0), cell(y0, x0 + 1), x - x0);
        const float bottom = Lerp(cell(y0 + 1, x0), cell(y0 + 1, x0 + 1), x - x0);
        return Lerp(top, bottom, y - y0);
    }

    bool AsteroidBeltManager::Load(const nlohmann::json &data, const Shader &shader) {
        m_parentID = data.value("parent", "sun");
        const auto c = data.value("color", std::vector<int>{150, 140, 125});
        m_color = {(unsigned char) c.at(0), (unsigned char) c.at(1), (unsigned char) c.at(2), 255};

        for (const auto &path: data.value("models", std::vector<std::string>{})) {
            Model model = LoadModel(path.c_str());
            if (model.meshCount == 0) {
                TraceLog(LOG_WARNING, "Asteroid model failed to load: %s", path.c_str());
                continue;
            }
            const BoundingBox box = GetModelBoundingBox(model);
            const Vector3 ext = Vector3Subtract(box.max, box.min);
            const float norm = 2.0f / std::max({ext.x, ext.y, ext.z});
            const Vector3 mid = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);
            model.transform = MatrixMultiply(MatrixTranslate(-mid.x, -mid.y, -mid.z),
                                             MatrixScale(norm, norm, norm));
            for (int i = 0; i < model.materialCount; ++i) model.materials[i].shader = shader;
            m_shapes.push_back(BuildShape(model, mid, norm));
            m_models.push_back(model);
        }
        if (m_models.empty()) return false;

        m_inner = data.at("inner_radius");
        m_outer = data.at("outer_radius");
        m_maxSize = data.value("max_size", 120.0f);
        m_lodPixels = data.value("lod_pixels", 8.0f);
        m_nearDistance = data.value("near_distance", 8000.0f);
        m_orbitSpeed = data.value("orbit_speed", 1.0f);

        const float half = data.value("height", 1000.0f) * 0.5f;
        const float minSize = data.value("min_size", 20.0f);
        const int count = data.value("count", 2000);

        std::mt19937 rng(data.value("seed", 1));
        auto range = [&](const float lo, const float hi) {
            return std::uniform_real_distribution<float>(lo, hi)(rng);
        };

        for (int i = 0; i < count; ++i) {
            m_rocks.push_back({
                range(m_inner, m_outer), range(0, 2.0f * PI), range(-half, half),
                range(minSize, m_maxSize), range(0, 360),
                Vector3Normalize({range(-1, 1), range(-1, 1), range(0.1f, 1)}),
                static_cast<int>(rng() % m_models.size())
            });
        }
        return true;
    }

    void AsteroidBeltManager::Draw(const Camera3D &cam, const Vector3 center, const float time,
                                   const Model &simpleRock) const {
        const Vector3 forward = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
        const float tanV = std::tan(cam.fovy * 0.5f * DEG2RAD);
        const float aspect = static_cast<float>(GetScreenWidth()) / GetScreenHeight();
        const float cosCone = 1.0f / std::sqrt(1.0f + tanV * tanV * (1.0f + aspect * aspect));
        const float focal = GetScreenHeight() * 0.5f / tanV;

        for (const auto &r: m_rocks) {
            const float a = r.angle + angularSpeed(r.radius) * time;
            const Vector3 p{
                center.x + r.radius * std::cos(a), center.y + r.height,
                center.z - r.radius * std::sin(a)
            };

            const Vector3 to = Vector3Subtract(p, cam.position);
            const float dist = Vector3Length(to);
            if (Vector3DotProduct(to, forward) < dist * cosCone - r.size * 2.0f) continue;

            const float pixels = r.size * focal / dist;

            if (dist < m_nearDistance || pixels > m_lodPixels) {
                DrawModelEx(m_models[r.type], p, r.axis, r.spin, {r.size, r.size, r.size}, WHITE);
            } else if (pixels > 2.0f) {
                DrawModelEx(simpleRock, p, r.axis, r.spin, {r.size, r.size * 0.7f, r.size * 0.85f}, m_color);
            } else {
                DrawLine3D(p, {p.x, p.y + dist * 0.0012f, p.z}, m_color);
            }
        }
    }

    AsteroidHit AsteroidBeltManager::ResolveCollision(const Vector3 center, const float time, Vector3 &pos,
                                                      const float radius, Vector3 &velocity,
                                                      const Vector3 shipVelocity) const {
        const float shipOrbit = std::hypot(pos.x - center.x, pos.z - center.z);
        const float margin = m_maxSize * 1.75f + radius; // 1.75 covers the corners of the model's box
        if (shipOrbit < m_inner - margin || shipOrbit > m_outer + margin) return {}; // not in the belt

        AsteroidHit strongest{};
        for (const auto &r: m_rocks) {
            const Shape &shape = m_shapes[r.type];
            const float reach = r.size * shape.max + radius;

            if (std::fabs(pos.y - center.y - r.height) > reach) continue;
            if (std::fabs(shipOrbit - r.radius) > reach) continue;

            const float w = angularSpeed(r.radius);
            const float a = r.angle + w * time;
            const Vector3 p{
                center.x + r.radius * std::cos(a), center.y + r.height,
                center.z - r.radius * std::sin(a)
            };
            const Vector3 away = Vector3Subtract(pos, p);
            const float dist = Vector3Length(away);
            if (dist >= reach || dist < 0.001f) continue;

            // Undo the rock's rotation to find which side of the model we are on
            const Vector3 n = Vector3Scale(away, 1.0f / dist);
            const Vector3 local = Vector3RotateByAxisAngle(n, r.axis, -r.spin * DEG2RAD);
            const float minDist = r.size * shape.At(local) + radius;
            if (dist >= minDist) continue;

            pos = Vector3Add(p, Vector3Scale(n, minDist));

            const Vector3 rockVel{-r.radius * w * std::sin(a), 0.0f, -r.radius * w * std::cos(a)};

            const float closing = -Vector3DotProduct(Vector3Subtract(shipVelocity, rockVel), n);
            const float s = r.size / 60.0f;
            strongest = Stronger(strongest, {true, std::max(0.0f, closing), s * s * s});

            const float into = Vector3DotProduct(Vector3Subtract(velocity, rockVel), n);
            if (into < 0.0f) {
                velocity = Vector3Subtract(velocity, Vector3Scale(n, into * 1.3f)); // small bounce
            }
        }
        return strongest;
    }
}
