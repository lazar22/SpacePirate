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
                                       const GameEngine::SpacePirate::KeyBindings &keyBindings) {
        loadStats(ship);

        m_movementController = new MovementController(m_movementStats, m_rotationStats, keyBindings);
        m_currentPos = startPos;

        m_playerCam = new CameraController(m_currentPos, m_movementStats.speed);
    }

    void PlayerController::Update(const float deltaTime, const SolarSystemManager &solar_system) {
        m_movementController->rotate(deltaTime, m_rotation);
        m_movementController->move(deltaTime, m_currentPos, m_rotation);
        m_movementController->boost(m_boostBar.current, m_boostBar.max, deltaTime);
        m_movementController->toggleMouseLock();

        m_gravityVelocity = Vector3Add(m_gravityVelocity,
                                       Vector3Scale(solar_system.GravityAt(m_currentPos), deltaTime));
        m_gravityVelocity = Vector3Scale(m_gravityVelocity, std::exp(-deltaTime));
        m_gravityVelocity = Vector3ClampValue(m_gravityVelocity, 0.0f, 300.0f); // Temp to be always escapable

        m_currentPos = Vector3Add(m_currentPos, Vector3Scale(m_gravityVelocity, deltaTime));
        solar_system.ResolveCollision(m_currentPos, m_modelSize * 0.04f, m_gravityVelocity);

        const Matrix look = MatrixMultiply(MatrixRotateX(m_rotation.x), MatrixRotateY(m_rotation.y));
        m_playerModel.SetTransform(MatrixMultiply(MatrixRotateZ(m_rotation.z), look));

        m_camera = m_playerCam->GetCamera(m_movementController->getSpeed(), m_currentPos, look, deltaTime);
    }

    void PlayerController::Draw(void) const {
        if (!m_playerModel.IsLoaded()) {
            std::cerr << "No model loaded" << std::endl;
            return;
        }

        DrawModel(m_playerModel.GetModel(), m_currentPos, m_playerModel.GetScale(), WHITE);
    }

    void PlayerController::DrawUI() const {
        constexpr float barWidth = 20.0f;
        constexpr float baseX = 10.0f;
        constexpr float offset = 10.0f;

        DrawRectangleV({baseX + barWidth + offset, 50}, {barWidth, m_healthBar.current}, GREEN);
        DrawRectangleV({baseX + (barWidth + offset) * 2, 50}, {barWidth, m_boostBar.current}, BLUE);
        DrawRectangleV({baseX + (barWidth + offset) * 3, 50}, {barWidth, m_plasmaBar.current}, RED);
        DrawRectangleV({baseX + (barWidth + offset) * 4, 50}, {barWidth, m_shieldBar.current}, PURPLE);

        const std::string speedText = "Speed: " + std::to_string(m_movementController->getSpeed());
        DrawText(speedText.c_str(), 500, 10, 24, WHITE);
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
