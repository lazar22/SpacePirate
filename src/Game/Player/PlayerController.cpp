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
                                       const GameEngine::SpacePirate::KeyBindings keyBindings) {
        loadStats(ship);

        m_movementController = new MovementController(m_movementStats, m_rotationStats, keyBindings);
        m_currentPos = startPos;

        m_playerCam = new CameraController(m_currentPos);
        // m_playerCam = CameraController(startPos).GetCamera();
    }

    void PlayerController::Update(const float deltaTime) {
        m_movementController->rotate(deltaTime, m_rotation);
        m_movementController->move(deltaTime, m_currentPos, m_rotation);
        m_movementController->boost(m_boostBar.current, m_boostBar.max, deltaTime);

        const Matrix look = MatrixMultiply(MatrixRotateX(m_rotation.x), MatrixRotateY(m_rotation.y));
        m_playerModel.transform = MatrixMultiply(MatrixRotateZ(m_rotation.z), look);

        // m_playerCam.position = Vector3Add(m_currentPos, Vector3Transform(m_camOffset, look));
        // m_playerCam.target = m_currentPos;
        m_camera = m_playerCam->GetCamera(m_movementController->getSpeed(), m_currentPos, look, deltaTime);
    }

    void PlayerController::Draw(void) const {
        if (!hasModel) {
            std::cerr << "No model loaded" << std::endl;
            return;
        }

        DrawModel(m_playerModel, m_currentPos, m_modelScale, WHITE);
    }

    void PlayerController::DrawUI() const {
        constexpr float barWidth = 20.0f;
        constexpr float baseX = 10.0f;
        constexpr float offset = 10.0f;

        DrawRectangleV({baseX + barWidth + offset, 50}, {barWidth, m_healthBar.current}, GREEN);
        DrawRectangleV({baseX + (barWidth + offset) * 2, 50}, {barWidth, m_boostBar.current}, BLUE);
        DrawRectangleV({baseX + (barWidth + offset) * 3, 50}, {barWidth, m_plasmaBar.current}, RED);
        DrawRectangleV({baseX + (barWidth + offset) * 4, 50}, {barWidth, m_shieldBar.current}, PURPLE);
    }

    void PlayerController::Unload() {
        if (hasModel) {
            UnloadModel(m_playerModel);
            m_playerModel = {};
            hasModel = false;
        }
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
        loadModel(stats["player_model_path"]);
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

    void PlayerController::loadModel(const std::string &modelPath) {
        if (hasModel) {
            UnloadModel(m_playerModel);
            m_playerModel = {};
            hasModel = false;
        }

        if (!modelPath.empty()) {
            m_playerModel = LoadModel(modelPath.c_str());
            hasModel = (m_playerModel.meshCount > 0);
        }

        if (!hasModel) {
            std::cerr << "Failed to load model from: " << modelPath << std::endl;
            Mesh fallbackMesh = GenMeshSphere(1.0f, 16, 16);
            m_playerModel = LoadModelFromMesh(fallbackMesh);
            hasModel = true;
        }

        const BoundingBox box = GetModelBoundingBox(m_playerModel);
        const Vector3 size = Vector3Subtract(box.max, box.min);
        const float largest = std::max({size.x, size.y, size.z});
        m_modelScale = largest > 0.0f ? m_modelSize / largest : 1.0f;
    }
}
