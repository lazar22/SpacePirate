//
// Created by roksa on 2026-12-22.
//

#include "PlayerController.h"

#include <iostream>
#include <ostream>

#include "raymath.h"
#include "CameraController/CameraController.h"

namespace Game::SpacePirate {
    PlayerController::PlayerController(const Vector3 startPos,
                                       const nlohmann::json &ship,
                                       const GameEngine::SpacePirate::KeyBindings &keyBindings) : m_keyBindings{
        keyBindings
    } {
        loadStats(ship);

        m_movementController = new MovementController(m_movementStats, m_rotationStats, keyBindings);
        m_currentPos = startPos;

        m_playerCam = new CameraController(m_currentPos, m_movementStats.speed);
    }

    void PlayerController::Update(const float deltaTime, const SolarSystemManager &solar_system) {
        const bool docked = m_nearStation
                            && !GameEngine::SpacePirate::IsBindingDown(m_keyBindings.forwardKey)
                            && !GameEngine::SpacePirate::IsBindingDown(m_keyBindings.backwardKey);
        if (docked) {
            m_currentPos = Vector3Add(m_currentPos, m_carry);
            m_gravityVelocity = {};
        }
        const Vector3 frameStart = m_currentPos;

        // Autofollow: turn towards the guide line
        const float yawBefore = m_rotation.y;
        m_movementController->rotate(deltaTime, m_rotation);
        if (Vector2Length(GetMouseDelta()) > 2.0f || std::fabs(m_rotation.y - yawBefore) > 0.001f) {
            m_sling.NotifySteering();
        }

        const auto assist = m_sling.GetAssist(m_currentPos, m_heading, m_movementController->getSpeed());
        if (assist.active) m_movementController->follow(assist.direction, assist.maxTurn, deltaTime, m_rotation);
        if (m_sling.IsArmed()) m_movementController->grip(deltaTime, m_rotation);

        // Move Player
        const Vector3 before = m_currentPos;
        m_movementController->move(deltaTime, m_currentPos, m_rotation);
        const Vector3 moved = Vector3Subtract(m_currentPos, before);

        if (Vector3Length(moved) > 0.001f) m_heading = Vector3Normalize(moved);

        m_movementController->boost(m_boostBar.current, m_boostBar.max, deltaTime); // Applay Boost
        m_movementController->toggleMouseLock(); // Lock/Unlock mouse cursor

        // Apply Celestial Gravity
        if (m_sling.IsArmed()) {
            m_gravityVelocity = Vector3Scale(m_gravityVelocity, std::exp(-4.0f * deltaTime)); // fade gravity out
        } else if (!docked) {
            m_gravityVelocity = Vector3Add(m_gravityVelocity,
                                           Vector3Scale(solar_system.GravityAt(m_currentPos), deltaTime));
        }
        m_gravityVelocity = Vector3Scale(m_gravityVelocity, std::exp(-deltaTime));
        m_gravityVelocity = Vector3ClampValue(m_gravityVelocity, 0.0f, 300.0f); // Temp to be always escapable

        // Slingshot
        if (!m_nearStation && GameEngine::SpacePirate::IsBindingPressed(m_keyBindings.slingshotLockKey))
            m_sling.SetArmed(!m_sling.IsArmed());
        m_currentPos = Vector3Add(m_currentPos, Vector3Scale(m_gravityVelocity, deltaTime));

        const float targetBoost = m_movementController->getSpeed() / m_movementStats.speed;
        m_shipBoost = Lerp(m_shipBoost, targetBoost, 1.0f - std::exp(-2.0f * deltaTime));
        const float slingSpeed = m_sling.GetBoost() * m_shipBoost;
        m_currentPos = Vector3Add(m_currentPos, Vector3Scale(m_heading, slingSpeed * deltaTime));

        if (assist.active && Vector3Length(moved) > 0.001f) {
            m_currentPos = Vector3Lerp(m_currentPos, assist.onPath, 1.0f - std::exp(-assist.pullRate * deltaTime));
        }

        const Vector3 shipVelocity = deltaTime > 0.0f
                                         ? Vector3Scale(Vector3Subtract(m_currentPos, frameStart), 1.0f / deltaTime)
                                         : Vector3{};

        const Vector3 beforeHit = m_currentPos;
        const AsteroidHit hit = solar_system.ResolveCollision(m_currentPos, m_modelSize * 0.04f,
                                                              m_gravityVelocity, shipVelocity);
        if (Vector3Distance(beforeHit, m_currentPos) > 0.001f) m_sling.Cancel();

        m_energyShield.Update(deltaTime, m_shieldBar);
        m_collisionCooldown = std::max(0.0f, m_collisionCooldown - deltaTime);

        if (hit.touched) {
            m_energyShield.Show(m_shieldBar);
            if (m_collisionCooldown <= 0.0f && hit.speed > 50.0f) {
                // 25 damage at speed 500 against a mass 1 rock
                TakeDamage(25.0f * (hit.speed / 500.0f) * std::sqrt(hit.mass), DamageType::Collision);
                m_collisionCooldown = 0.5f;
            }
        }

        if (deltaTime > 0.0f) {
            m_actualSpeed = Vector3Distance(frameStart, m_currentPos) / deltaTime;
        }

        m_sling.Update(deltaTime, m_currentPos, m_heading, m_movementStats.speed, solar_system);

#if defined(_DEBUG) || !defined(NDEBUG)
        if (IsKeyPressed(KEY_G)) m_sling.SetTier((m_sling.GetTier() + 1) % 4); // test the tiers
#endif

        const Matrix look = MatrixMultiply(MatrixRotateX(m_rotation.x), MatrixRotateY(m_rotation.y));
        m_playerModel.SetTransform(MatrixMultiply(MatrixRotateZ(m_rotation.z), look));

        // Player Camera
        const float camSpeed = std::min(m_movementController->getSpeed() + m_sling.GetBoost(),
                                        m_movementStats.speed * 3.0f);
        m_camera = m_playerCam->GetCamera(camSpeed, m_currentPos, look, deltaTime);
    }

    void PlayerController::Draw(void) const {
        if (!m_playerModel.IsLoaded()) {
            std::cerr << "No model loaded" << std::endl;
            return;
        }

        DrawModel(m_playerModel.GetModel(), m_currentPos, m_playerModel.GetScale(), WHITE);
        m_sling.DrawGuide(m_modelSize * 0.4f);
    }

    void PlayerController::DrawUI() const {
        constexpr float barWidth = 20.0f;
        constexpr float baseX = 10.0f;
        constexpr float offset = 10.0f;

        DrawRectangleV({baseX + barWidth + offset, 50}, {barWidth, m_healthBar.current}, GREEN);
        DrawRectangleV({baseX + (barWidth + offset) * 2, 50}, {barWidth, m_boostBar.current}, BLUE);
        DrawRectangleV({baseX + (barWidth + offset) * 3, 50}, {barWidth, m_plasmaBar.current}, RED);
        DrawRectangleV({baseX + (barWidth + offset) * 4, 50}, {barWidth, m_shieldBar.current}, PURPLE);

        DrawText(TextFormat("Speed: %.0f", m_actualSpeed), 500, 10, 24, WHITE);

        DrawText(TextFormat("Sling: %.0f%%  Boost: +%.0f  Guide tier: %d",
                            m_sling.GetCharge() * 100.0f, m_sling.GetBoost(), m_sling.GetTier()),
                 500, 40, 24, WHITE);
        DrawText(m_sling.IsArmed() ? "SLINGSHOT ARMED (F)" : "Slingshot off (F)", 500, 70, 24, WHITE);
    }

    void PlayerController::WriteState(nlohmann::json &ship) const {
        const auto write = [&ship](const char *key, const BarStat &bar) {
            ship["bars"][key]["current"] = bar.current;
        };
        write("health", m_healthBar);
        write("fuel", m_fuelBar);
        write("boost", m_boostBar);
        write("plasma", m_plasmaBar);
        write("shield", m_shieldBar);

        for (const auto &[id, state]: m_upgrades.items())
            if (state.is_object()) ship["upgrades"][id]["level"] = state.value("level", 0);
    }

    void PlayerController::ApplyUpgrades(const nlohmann::json &catalog, const bool justBought) {
        const auto bonus = [&](const std::string &id) {
            for (const auto &u: catalog) {
                if (u.at("id") != id) continue;
                const auto s = m_upgrades.value(id, nlohmann::json::object());
                return std::min(s.value("level", 0), s.value("max", 0)) * u.value("per_level", 0.0f);
            }
            return 0.0f;
        };

        m_movementStats = m_baseStats;
        m_movementStats.speed += bonus("speed");
        m_movementStats.boost_speed += bonus("speed");
        m_movementStats.acceleration += bonus("acceleration");
        m_movementController->SetStats(m_movementStats);
        m_sling.SetTier(static_cast<int>(bonus("slingshot")));
        m_energyShield.SetReflection(bonus("shield_reflection") > 0.0f);
        m_energyShield.SetRegenUpgrades(bonus("shield_cooldown"), bonus("shield_regen"));

        BarStat *bars[] = {&m_healthBar, &m_fuelBar, &m_boostBar, &m_plasmaBar, &m_shieldBar};
        const char *ids[] = {"health", "fuel", "boost", "plasma", "shield"};
        for (int i = 0; i < 5; i++) {
            const float max = m_baseMax[i] + bonus(ids[i]);
            if (justBought) bars[i]->current += max - bars[i]->max;
            bars[i]->max = max;
        }
    }

    void PlayerController::TakeDamage(const float damage, const DamageType type) {
        const float hull = m_energyShield.Absorb(damage, type, m_shieldBar);
        m_healthBar.current = std::max(0.0f, m_healthBar.current - hull);
    }

    void PlayerController::loadStats(const nlohmann::json &stats) {
        if (stats.contains("speed_stats") && stats["speed_stats"].is_object()) {
            m_movementStats.speed = stats["speed_stats"]["speed"];
            m_movementStats.acceleration = stats["speed_stats"]["acceleration"];
            m_movementStats.drag = stats["speed_stats"]["drag"];
        } else {
            std::cerr << "Failed to load speed stats from: " << stats << std::endl;
        }

        if (stats.contains("boost_stats") && stats["boost_stats"].is_object()) {
            m_movementStats.boost_speed = stats["boost_stats"]["speed"];
            m_movementStats.boost_drain = stats["boost_stats"]["drain"];
            m_movementStats.boost_refill = stats["boost_stats"]["refill"];
        } else {
            std::cerr << "Failed to load boost stats from: " << stats << std::endl;
        }

        if (stats.contains("rotation_stats") && stats["rotation_stats"].is_object()) {
            m_rotationStats.maxPitch = stats["rotation_stats"]["max_pitch"];
            m_rotationStats.maxRoll = stats["rotation_stats"]["max_roll"];
            m_rotationStats.returnDelay = stats["rotation_stats"]["return_delay"];
            m_rotationStats.returnSpeed = stats["rotation_stats"]["return_speed"];
        } else {
            std::cerr << "Failed to load rotation stats from: " << stats << std::endl;
        }

        m_upgrades = stats.value("upgrades", nlohmann::json::object());

        if (stats.contains("bars") && stats["bars"].is_object()) {
            const auto &bars = stats["bars"];
            loadBars(bars, "health", m_healthBar);
            loadBars(bars, "fuel", m_fuelBar);
            loadBars(bars, "boost", m_boostBar);
            loadBars(bars, "plasma", m_plasmaBar);
            loadBars(bars, "shield", m_shieldBar);
        }

        m_modelSize = stats.value("model_size", 2.0f);
        m_playerModel.Load3DModel(stats["player_model_path"], m_modelSize);

        m_baseStats = m_movementStats;
        const BarStat *bars[] = {&m_healthBar, &m_fuelBar, &m_boostBar, &m_plasmaBar, &m_shieldBar};
        for (int i = 0; i < 5; i++) m_baseMax[i] = bars[i]->max;

        m_energyShield.Load(stats.at("energy_shiled_model_path").get<std::string>(), m_modelSize * 1.8f);
        const auto shield = stats.value("shield_stats", nlohmann::json::object());
        m_energyShield.SetRegenStats({
            shield.value("regen_delay", 5.0f),
            shield.value("regen_rate", 2.0f),
            shield.value("regen_accel", 1.5f),
            shield.value("regen_max_rate", 20.0f)
        });
    }

    void PlayerController::loadBars(const nlohmann::json &barsJson, const std::string_view key, BarStat &out) {
        if (!barsJson.contains(key) || !barsJson[key].is_object()) {
            std::cerr << "Failed to load bar stats from: " << barsJson << std::endl;
            return;
        }

        const auto &entry = barsJson[key];
        out.max = entry.value("max", out.max);
        out.current = entry.value("current", out.current);
    }

#if defined(_DEBUG) || !defined(NDEBUG)
    void PlayerController::Teleport(const SolarSystemManager &solar_system) {
        if (IsKeyPressed(KEY_ONE)) {
            solar_system.GetCoordinates("sun", m_currentPos);
        }

        if (IsKeyPressed(KEY_TWO)) {
            solar_system.GetCoordinates("mercury", m_currentPos);
        }

        if (IsKeyPressed(KEY_THREE)) {
            solar_system.GetCoordinates("venus", m_currentPos);
        }

        if (IsKeyPressed(KEY_FOUR)) {
            solar_system.GetCoordinates("earth", m_currentPos);
        }

        if (IsKeyPressed(KEY_FIVE)) {
            solar_system.GetCoordinates("mars", m_currentPos);
        }

        if (IsKeyPressed(KEY_SIX)) {
            solar_system.GetCoordinates("jupiter", m_currentPos);
        }

        if (IsKeyPressed(KEY_SEVEN)) {
            solar_system.GetCoordinates("saturn", m_currentPos);
        }

        if (IsKeyPressed(KEY_EIGHT)) {
            solar_system.GetCoordinates("uranus", m_currentPos);
        }

        if (IsKeyPressed(KEY_NINE)) {
            solar_system.GetCoordinates("neptune", m_currentPos);
        }
    }
#endif
}
