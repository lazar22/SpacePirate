//
// Created by roksa on 2026-12-22.
//

#include "PlayerController.h"

#include <iostream>
#include <ostream>

#include "raymath.h"

namespace Game::SpacePirate {
    PlayerController::PlayerController(const Vector3 startPos,
                                       const nlohmann::json &ship,
                                       GameEngine::SpacePirate::KeyBindings keyBindings) {
        loadStats(ship);

        PlayerMovement stats;
        stats.speed = m_speed;
        stats.acceleration = m_acceleration;
        stats.drag = m_drag;

        m_movementController = new MovementController(stats, keyBindings);
        m_currentPos = startPos;

        m_playerCam.position = Vector3Add(m_currentPos, m_camOffset);
        m_playerCam.target = m_currentPos;
        m_playerCam.up = {0.0f, 1.0f, 0.0f};
        m_playerCam.fovy = m_FOV;
        m_playerCam.projection = CAMERA_PERSPECTIVE;
    }

    void PlayerController::Update(const float deltaTime) {
        if (m_movementController->move(deltaTime, m_currentPos)) {
            m_playerCam.target = m_currentPos;
            m_playerCam.position = Vector3Add(m_currentPos, m_camOffset);

            std::cout << "Moved: " <<
                    "[x: " << m_currentPos.x <<
                    ", y: " << m_currentPos.y <<
                    ", z: " << m_currentPos.z
                    << "]" << std::endl;
        }
    }

    void PlayerController::Draw(void) const {
        if (!hasModel) {
            std::cerr << "No model loaded" << std::endl;
            return;
        }

        DrawModel(m_playerModel, m_currentPos, m_modelScale, WHITE);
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
            m_speed = stats["speed_stats"]["speed"];
            m_acceleration = stats["speed_stats"]["acceleration"];
            m_drag = stats["speed_stats"]["drag"];
        } else {
            std::cerr << "Failed to load stats from: " << stats << std::endl;
        }

        if (stats.contains("bars") && stats["bars"].is_object()) {
            const auto &bars = stats["bars"];
            loadBars(bars, "health", m_healthBar);
            loadBars(bars, "fuel", m_fuelBar);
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
