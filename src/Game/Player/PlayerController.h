//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_PLAYERCONTROLLER_H
#define SPACEPIRATE_PLAYERCONTROLLER_H

#include <nlohmann/json.hpp>

#include "EnergyShieldController/EnergyShieldController.h"
#include "Game/Planets/SolarSystem/SolarSystemManager.h"
#include "SlingshotController/SlingshotController.h"
#include "MovementController/MovementController.h"
#include "GameEngine/ModelLoader/ModelLoader.h"
#include "CameraController/CameraController.h"
#include "BarStat.h"

namespace Game::SpacePirate {
    struct PlayerBars {
        BarStat health{};
        BarStat fuel{};
        BarStat boost{};
        BarStat plasma{};
        BarStat shield{};
    };

    class PlayerController {
    public:
        PlayerController(Vector3 startPos, const nlohmann::json &ship,
                         const GameEngine::SpacePirate::KeyBindings &keyBindings);

        void Update(float deltaTime, const SolarSystemManager &solar_system);

        void Draw(void) const;

        void DrawUI(void) const;

        [[nodiscard]] Camera3D GetCamera(void) const { return m_camera; }

        Vector3 GetCamOffset(void) const { return m_camOffset; }

        void WriteState(nlohmann::json &ship) const;

        Vector3 GetPosition(void) const { return m_currentPos; }

        void ApplyUpgrades(const nlohmann::json &catalog, bool justBought = false);

        nlohmann::json &Upgrades() { return m_upgrades; }

        void SetNearStation(const bool near) { m_nearStation = near; }

        void SetCarry(const Vector3 &delta) { m_carry = delta; }

        void TakeDamage(float damage, DamageType type);

        void DrawShield() const { m_energyShield.Draw(m_currentPos); }

#if defined(_DEBUG) || !defined(NDEBUG)
        void Teleport(const SolarSystemManager &solar_system);
#endif

    private:
        void loadStats(const nlohmann::json &stats);

        void loadBars(const nlohmann::json &barsJson, const std::string_view key, BarStat &out);

    private:
        GameEngine::SpacePirate::KeyBindings m_keyBindings;

        nlohmann::json m_upgrades = nlohmann::json::object();

        Vector3 m_camOffset = {0.0f, 2.8f, -6.9f};
        Vector3 m_currentPos;
        Vector3 m_rotation{0.0f, 0.0f, 0.0f};
        Vector3 m_gravityVelocity{0.0f, 0.0f, 0.0f};
        Vector3 m_carry{};

        CameraController *m_playerCam;
        Camera3D m_camera;

        GameEngine::SpacePirate::ModelLoader m_playerModel;

        float m_modelSize = 2.0f;
        float m_modelRotationAngle = 0.0f;
        float m_forwardSign{1.0f};
        float m_actualSpeed{0.0f};
        float m_shipBoost{1.0f};
        float m_FOV{60.0f};
        float m_baseMax[5]{};
        float m_collisionCooldown{0.0f};

        MovementController *m_movementController{nullptr};

        SlingshotController m_sling;
        Vector3 m_heading{0.0f, 0.0f, 1.0f};

        EnergyShieldController m_energyShield;

        PlayerMovement m_movementStats{};
        PlayerMovement m_baseStats{};

        PlayerRotation m_rotationStats{};

        BarStat m_healthBar{100.0f};
        BarStat m_fuelBar{100.0f};
        BarStat m_boostBar{100.0f};
        BarStat m_plasmaBar{100.0f};
        BarStat m_shieldBar{100.0f};

        bool m_nearStation = false;
    };
}

#endif //SPACEPIRATE_PLAYERCONTROLLER_H
