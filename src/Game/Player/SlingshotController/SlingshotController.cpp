#include "SlingshotController.h"

#include <algorithm>
#include <cmath>

#include "raymath.h"
#include "rlgl.h"
#include "Game/Planets/CelestialBody/CelestialBodyManager.h"

namespace Game::SpacePirate {
    namespace {
        // Tuning values. Distances are altitudes measured in planet radii.
        constexpr float IDEAL_ALT = 0.6f;
        constexpr float TOLERANCE = 0.15f; // full score inside this error
        constexpr float FALLOFF = 0.7f; // score reaches 0 this far past it
        constexpr float BAND_ALT = 1.4f; // slingshot zone
        constexpr float GUIDE_RANGE = 8.0f; // distance from center, in radii
        constexpr float NEEDED_SWEEP = 140.0f * DEG2RAD;
        constexpr float MIN_SWEEP = 115.0f * DEG2RAD; // leave earlier than this = missed
        constexpr float GUIDE_ARC = 145.0f * DEG2RAD;
        constexpr float MAX_RADIAL = 0.35f; // how "sideways" you must fly
        constexpr float BOOST_MULTIPLIER = 4.0f; // perfect sling: +4x base speed
        constexpr float BOOST_FADE = 6.0f; // seconds
        constexpr int TIER2_MISS_PERCENT = 40;

        // Autofollow per tier (index 0 = no upgrade)
        constexpr float TURN_HELP[4]{0.0f, 1.1f, 1.5f, 2.0f}; // x the turn rate the orbit needs
        constexpr float PULL_RATE[4]{0.0f, 0.0f, 0.3f, 0.8f}; // nudge back onto the line
        constexpr float ASSIST_REACH{0.6f}; // in radii, further away = you're on your own
    }

    void SlingshotController::SetTier(const int tier) {
        m_tier = std::clamp(tier, 0, 3);
        m_path.clear();
        m_error = 0.0f;
        m_body = nullptr;
        m_rolledBody = nullptr;
    }

    void SlingshotController::SetArmed(const bool armed) {
        m_armed = armed;
        m_body = nullptr; // pick a new target on the next activation
        m_manualTimer = 0.0f;
        m_path.clear();
        m_hasPrev = false;
        resetRide();
    }

    float SlingshotController::GetCharge() const {
        return std::min(Vector3Length(m_sweep) / NEEDED_SWEEP, 1.0f);
    }

    void SlingshotController::resetRide() {
        m_sweep = {};
        m_errorSum = 0.0f;
        m_angleSum = 0.0f;
    }

    void SlingshotController::release(const float baseSpeed) {
        const float error = m_angleSum > 0.0f ? m_errorSum / m_angleSum : 1.0f;
        const float quality = Clamp(1.0f - std::max(error - TOLERANCE, 0.0f) / FALLOFF, 0.0f, 1.0f);
        m_boost = std::max(m_boost, baseSpeed * BOOST_MULTIPLIER * GetCharge() * quality);
        SetArmed(false); // one slingshot per activation
    }

    void SlingshotController::Update(const float dt, const Vector3 shipPos, const Vector3 shipDir,
                                     const float baseSpeed, const SolarSystemManager &solar) {
        m_boost *= std::exp(-dt / BOOST_FADE); // *= so it fades out
        if (m_boost < 1.0f) m_boost = 0.0f;

        m_manualTimer = std::max(m_manualTimer - dt, 0.0f);
        if (!m_armed) return;

        // The target stays locked until the sling fires, F is pressed or you fly out of range.
        if (!m_body) {
            m_body = solar.LookedAtBody(shipPos, shipDir, GUIDE_RANGE);
            if (!m_body) return;
            m_path.clear();
            m_hasPrev = false;
            resetRide();

            if (m_body != m_rolledBody) {
                // toggling F doesn't reroll
                m_rolledBody = m_body;
                m_error = 0.0f;
                if (m_tier == 2 && GetRandomValue(1, 100) <= TIER2_MISS_PERCENT) {
                    const float size = GetRandomValue(30, 45) / 100.0f;
                    m_error = GetRandomValue(0, 1) ? size : -size;
                }
            }
        }

        CelestialBodyManager *body = m_body;
        const float radius = body->GetBodyRadius();
        const Vector3 rel = Vector3Subtract(shipPos, body->GetPosition());
        const float dist = Vector3Length(rel);
        const float altitude = dist / radius - 1.0f;

        if (dist > radius * GUIDE_RANGE) {
            m_body = nullptr;
            m_path.clear();
            m_hasPrev = false;
            resetRide();
            return;
        }

        if (altitude > BAND_ALT) {
            if (Vector3Length(m_sweep) >= MIN_SWEEP) release(baseSpeed); // left early
            else resetRide(); // missed: no boost, stays armed
        } else if (m_hasPrev) {
            const Vector3 step = Vector3Subtract(rel, m_prevRel);
            const float radial = std::fabs(Vector3DotProduct(Vector3Normalize(step), Vector3Normalize(rel)));

            if (Vector3Length(step) > 0.001f && radial < MAX_RADIAL) {
                const Vector3 from = Vector3Normalize(m_prevRel), to = Vector3Normalize(rel);
                const Vector3 axis = Vector3CrossProduct(from, to);
                const float angle = std::atan2(Vector3Length(axis), Vector3DotProduct(from, to));

                m_sweep = Vector3Add(m_sweep, Vector3Scale(Vector3Normalize(axis), angle));
                m_errorSum += std::fabs(altitude - IDEAL_ALT) * angle;
                m_angleSum += angle;

                if (Vector3Length(m_sweep) >= NEEDED_SWEEP) release(baseSpeed);
            }
        }

        if (m_hasPrev) m_motion = Vector3Subtract(rel, m_prevRel);
        m_prevRel = rel;
        m_hasPrev = true;

        if (m_tier == 0 || !m_armed) return; // !m_armed: the sling just fired

        // Strayed far from the line: give up this swing and start over from here.
        if (!m_path.empty() && m_tier > 1 && distanceToPath(rel) > radius * ASSIST_REACH) {
            resetRide();
            m_path.clear();
        }

        const bool riding = Vector3Length(m_sweep) > 10.0f * DEG2RAD;
        if (m_path.empty() || (m_tier > 1 && !riding &&
                               (distanceToPath(rel) > radius * 0.15f ||
                                Vector3DotProduct(shipDir, m_planDir) < 0.9f))) {
            plan(rel, shipDir, radius);
        }
    }

    void SlingshotController::plan(const Vector3 rel, const Vector3 shipDir, const float bodyRadius) {
        m_path.clear();
        m_progress = 0;
        m_planDir = shipDir;

        const float orbit = bodyRadius * (1.0f + IDEAL_ALT + m_error);
        const Vector3 up{0.0f, 1.0f, 0.0f};

        if (m_tier == 1) {
            // just the ring around the planet
            for (int i = 0; i <= 64; ++i) {
                const float a = 2.0f * PI * i / 64.0f;
                m_path.push_back({std::cos(a) * orbit, 0.0f, std::sin(a) * orbit});
            }
            return;
        }

        const float dist = Vector3Length(rel);
        const Vector3 u = Vector3Normalize(rel);

        // Flying away from the planet: no line, so the assist never drags you into a U-turn.
        if (Vector3DotProduct(shipDir, u) > 0.35f) return;

        // Orbit the way you are already heading.
        Vector3 normal = Vector3CrossProduct(u, shipDir);
        if (Vector3Length(normal) < 0.15f) {
            // aimed dead center: go around flat
            normal = Vector3Subtract(up, Vector3Scale(u, Vector3DotProduct(up, u)));
            if (Vector3Length(normal) < 0.01f) normal = Vector3CrossProduct(u, {0.0f, 0.0f, 1.0f});
        }
        normal = Vector3Normalize(normal);

        const float entry = dist > orbit ? std::acos(orbit / dist) : 0.0f;
        const float startRadius = std::min(dist, orbit);
        const Vector3 entryPos = Vector3Scale(Vector3RotateByAxisAngle(u, normal, entry), startRadius);
        const Vector3 entryDir = Vector3Normalize(Vector3CrossProduct(normal, entryPos));

        // Approach: a curve that starts the way you are flying and meets the orbit smoothly.
        const float handle = Vector3Distance(rel, entryPos) * 0.4f;
        const Vector3 c1 = Vector3Add(rel, Vector3Scale(shipDir, handle));
        const Vector3 c2 = Vector3Subtract(entryPos, Vector3Scale(entryDir, handle));

        constexpr int approach = 24;
        for (int i = 0; i < approach && handle > bodyRadius * 0.02f; ++i) {
            const float t = static_cast<float>(i) / approach, v = 1.0f - t;
            Vector3 p = Vector3Add(Vector3Scale(rel, v * v * v), Vector3Scale(c1, 3.0f * v * v * t));
            p = Vector3Add(p, Vector3Add(Vector3Scale(c2, 3.0f * v * t * t), Vector3Scale(entryPos, t * t * t)));
            if (Vector3Length(p) < startRadius) p = Vector3Scale(Vector3Normalize(p), startRadius);
            m_path.push_back(p);
        }

        constexpr int steps = 48;
        for (int i = 0; i <= steps; ++i) {
            const float t = static_cast<float>(i) / steps;
            const float r = Lerp(startRadius, orbit, std::min(t * 4.0f, 1.0f));
            m_path.push_back(Vector3Scale(Vector3RotateByAxisAngle(u, normal, entry + GUIDE_ARC * t), r));
        }

        // Exit straight
        const Vector3 end = m_path.back();
        const Vector3 tangent = Vector3Normalize(Vector3CrossProduct(normal, end));
        m_path.push_back(Vector3Add(end, Vector3Scale(tangent, bodyRadius * 3.0f)));
    }

    SlingshotController::Assist SlingshotController::GetAssist(const Vector3 shipPos, const Vector3 shipDir,
                                                               const float speed) {
        Assist assist;
        if (!m_armed || m_tier == 0 || !m_body || m_path.size() < 2) return assist;

        const float radius = m_body->GetBodyRadius();
        const Vector3 center = m_body->GetPosition();
        const Vector3 rel = Vector3Subtract(shipPos, center);
        const size_t segments = m_path.size() - 1;
        const bool ring = m_tier == 1;

        // Find the closest segment. A planned path only looks a bit ahead, so it can't skip to the exit.
        size_t best = m_progress;
        float bestDist = INFINITY, bestT = 0.0f;
        const size_t first = ring ? 0 : m_progress;
        const size_t last = ring ? segments : std::min(m_progress + 6, segments);
        for (size_t i = first; i < last; ++i) {
            const Vector3 ab = Vector3Subtract(m_path[i + 1], m_path[i]);
            const float len = Vector3LengthSqr(ab);
            const float t = len > 0.0f
                                ? Clamp(Vector3DotProduct(Vector3Subtract(rel, m_path[i]), ab) / len, 0.0f, 1.0f)
                                : 0.0f;
            const float d = Vector3Distance(rel, Vector3Add(m_path[i], Vector3Scale(ab, t)));
            if (d < bestDist) {
                best = i;
                bestDist = d;
                bestT = t;
            }
        }
        if (bestDist > radius * ASSIST_REACH) return assist;
        m_progress = best;

        const Vector3 closest = Vector3Lerp(m_path[best], m_path[best + 1], bestT);

        // The ring can be flown both ways: keep going the way the ship is already moving.
        int step = 1;
        if (ring) {
            const Vector3 along = Vector3Subtract(m_path[best + 1], m_path[best]);
            if (Vector3DotProduct(m_motion, along) < 0.0f) step = -1;
        }

        // Aim at a point a bit further down the line.
        float remaining = std::max(radius * 0.3f, speed * 0.5f);
        Vector3 aim = closest;
        size_t node = step > 0 ? best + 1 : best;
        for (size_t n = 0; n < segments; ++n) {
            const float d = Vector3Distance(aim, m_path[node]);
            if (d >= remaining) {
                aim = Vector3Lerp(aim, m_path[node], remaining / d);
                break;
            }
            remaining -= d;
            aim = m_path[node];
            if (ring) node = (node + segments + step) % segments;
            else if (node < segments) ++node;
            else break;
        }

        // 0 while you steer, then back to 1 over 0.6 seconds
        const float weight = Clamp(1.0f - m_manualTimer / 0.6f, 0.0f, 1.0f);
        const Vector3 direction = Vector3Normalize(Vector3Subtract(aim, rel));
        if (weight <= 0.0f || Vector3DotProduct(direction, shipDir) < 0.25f) return assist; // never force a big turn

        const float orbitTurn = speed / (radius * (1.0f + IDEAL_ALT));
        assist.active = true;
        assist.direction = direction;
        assist.onPath = Vector3Add(center, closest);
        assist.maxTurn = Clamp(orbitTurn * TURN_HELP[m_tier], 0.4f, 2.5f) * weight;
        assist.pullRate = PULL_RATE[m_tier] * weight;
        return assist;
    }

    float SlingshotController::distanceToPath(const Vector3 rel) const {
        float best = INFINITY;
        for (size_t i = 1; i < m_path.size(); ++i) {
            const Vector3 ab = Vector3Subtract(m_path[i], m_path[i - 1]);
            const float len = Vector3LengthSqr(ab);
            const float t = len > 0.0f
                                ? Clamp(Vector3DotProduct(Vector3Subtract(rel, m_path[i - 1]), ab) / len, 0.0f, 1.0f)
                                : 0.0f;
            best = std::min(best, Vector3Distance(rel, Vector3Add(m_path[i - 1], Vector3Scale(ab, t))));
        }
        return best;
    }

    void SlingshotController::DrawGuide(const float thickness) const {
        if (!m_body || m_path.size() < 2) return;

        const Vector3 center = m_body->GetPosition();
        auto drawLine = [&](const Color color) {
            for (size_t i = 1; i < m_path.size(); ++i) {
                const Vector3 a = Vector3Add(center, m_path[i - 1]);
                const Vector3 b = Vector3Add(center, m_path[i]);
                DrawCylinderEx(a, b, thickness, thickness, 6, color);
                DrawLine3D(a, b, color); // Stays visible when far away
            }
            rlDrawRenderBatchActive();
        };

        rlDrawRenderBatchActive();
        rlDisableDepthMask();

        rlDisableDepthTest(); // faint pass: shows through planets
        drawLine(Fade(GREEN, 0.25f));

        rlEnableDepthTest(); // bright pass: only the part in front
        drawLine(Fade(GREEN, 0.5f));

        rlEnableDepthMask();
    }
}
