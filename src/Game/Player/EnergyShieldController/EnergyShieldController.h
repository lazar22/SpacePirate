//
// Created by roksa on 2027-01-02.
//

#ifndef SPACEPIRATE_ENERGYSHIELDCONTROLLER_H
#define SPACEPIRATE_ENERGYSHIELDCONTROLLER_H

#include <string>

#include "raylib.h"
#include "Game/Player/BarStat.h"
#include "GameEngine/ModelLoader/ModelLoader.h"

namespace Game::SpacePirate {
    enum class DamageType { Laser, Collision };

    struct ShieldRegen {
        float delay{5.0f}; // seconds without impact before recharging
        float rate{2.0f}; // starting points per second
        float accel{1.5f}; // rate gained per second of recharging
        float maxRate{20.0f};
    };

    class EnergyShieldController {
    public:
        void Load(const std::string &path, float size);

        // Drains the shield and returns the damage left over for the hull
        float Absorb(float damage, DamageType type, BarStat &shield);

        // Makes the shield visible without damaging it (does nothing if broken)
        void Show(const BarStat &shield);

        void SetReflection(const bool enabled) { m_reflection = enabled; }

        void Update(float deltaTime, BarStat &shield);

        void SetRegenStats(const ShieldRegen &stats) { m_regen = stats; }

        void SetRegenUpgrades(const float delayReduction, const float rateBonus) {
            m_delayReduction = delayReduction;
            m_rateBonus = rateBonus;
        }

        // Call after all opaque objects have been drawn
        void Draw(Vector3 position) const;

    private:
        static constexpr float VISIBLE_TIME = 2.0f;
        static constexpr float FADE_TIME = 0.6f;
        static constexpr float FLASH_TIME = 0.25f;
        static constexpr float REFLECT_MULTIPLIER = 0.5f;

        GameEngine::SpacePirate::ModelLoader m_model;
        ShieldRegen m_regen{};

        float m_sinceImpact{0.0f};
        float m_delayReduction{0.0f};
        float m_rateBonus{0.0f};
        float m_visibleTimer{0.0f};
        float m_flashTimer{0.0f};
        float m_spin{0.0f};
        
        bool m_reflection{false};
    };
}

#endif //SPACEPIRATE_ENERGYSHIELDCONTROLLER_H
