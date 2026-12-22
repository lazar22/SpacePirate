//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_PLAYERCONTROLLER_H
#define SPACEPIRATE_PLAYERCONTROLLER_H

#include "MovementController/MovementController.h"

#include <nlohmann/json.hpp>

namespace Game::SpacePirate {
    struct BarStat {
        float max{100.0f};
        float current{100.0f};
    };

    struct PlayerBars {
        BarStat health{};
        BarStat fuel{};
        BarStat plasma{};
        BarStat shield{};
    };

    class PlayerController {
    public:
        PlayerController(Vector3 startPos, const nlohmann::json &ship,
                         GameEngine::SpacePirate::KeyBindings keyBindings);

        ~PlayerController() { Unload(); };

        void Update(float deltaTime);

        void Draw(void) const;

        [[nodiscard]] Camera3D GetCamera(void) const { return m_playerCam; }

        void Unload(void);

        Vector3 GetCamOffset(void) const { return m_camOffset; }

    private:
        void loadStats(const nlohmann::json &stats);

        void loadBars(const nlohmann::json &barsJson, const std::string_view key, BarStat &out);

        void loadModel(const std::string &modelPath);

    private:
        Vector3 m_camOffset = {0.0f, 2.8f, -6.9f};
        Vector3 m_currentPos;
        Camera3D m_playerCam;

        Mesh m_playerMesh;
        Model m_playerModel;
        bool hasModel{false};

        float m_modelSize = 2.0f;
        float m_modelScale = 1.0f;

        MovementController *m_movementController{nullptr};

        float m_speed{5.0f};
        float m_acceleration{20.0f};
        float m_drag{2.5f};

        BarStat m_healthBar{100.0f};
        BarStat m_fuelBar{100.0f};
        BarStat m_plasmaBar{100.0f};
        BarStat m_shieldBar{100.0f};

        float m_FOV{60.0f};
    };
}

#endif //SPACEPIRATE_PLAYERCONTROLLER_H
