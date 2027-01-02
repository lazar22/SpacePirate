//
// Created by roksa on 2027-01-02.
//

#include "EnergyShieldController.h"

#include <algorithm>

#include "raymath.h"
#include "rlgl.h"

namespace Game::SpacePirate {
    void EnergyShieldController::Load(const std::string &path, const float size) {
        m_model.Load3DModel(path, size);
    }

    float EnergyShieldController::Absorb(float damage, const DamageType type, BarStat &shield) {
        if (damage <= 0.0f) return 0.0f;

        m_sinceImpact = 0.0f;

        if (shield.current <= 0.0f) return damage;

        if (type == DamageType::Laser && m_reflection) { damage *= REFLECT_MULTIPLIER; }

        const float absorbed = std::min(damage, shield.current);
        shield.current -= absorbed;

        if (shield.current > 0.0f) {
            m_visibleTimer = VISIBLE_TIME;
            m_flashTimer = FLASH_TIME;
        } else {
            m_visibleTimer = 0.0f;
            m_flashTimer = 0.0f;
        }

        return damage - absorbed;
    }

    void EnergyShieldController::Show(const BarStat &shield) {
        if (shield.current > 0.0f) m_visibleTimer = VISIBLE_TIME;
    }

    void EnergyShieldController::Update(const float deltaTime, BarStat &shield) {
        m_visibleTimer = std::max(0.0f, m_visibleTimer - deltaTime);
        m_flashTimer = std::max(0.0f, m_flashTimer - deltaTime);

        m_spin += 0.6f * deltaTime;
        m_sinceImpact += deltaTime;

        const float regenTime = m_sinceImpact - std::max(0.0f, m_regen.delay - m_delayReduction);
        if (regenTime > 0.0f && shield.current < shield.max) {
            const float rate = std::min(m_regen.maxRate, m_regen.rate + m_regen.accel * regenTime);
            shield.current = std::min(shield.max, shield.current + rate * (1.0f + m_rateBonus) * deltaTime);
        }

        m_model.SetTransform(MatrixRotateY(m_spin));
    }

    void EnergyShieldController::Draw(const Vector3 position) const {
        if (m_visibleTimer <= 0.0f || !m_model.IsLoaded()) return;

        const float fade = std::min(1.0f, m_visibleTimer / FADE_TIME);
        const float flash = m_flashTimer / FLASH_TIME;
        const float alpha = fade * (0.08f + 0.08f * flash);

        rlDrawRenderBatchActive();
        rlDisableDepthMask();
        rlDisableBackfaceCulling();
        BeginBlendMode(BLEND_ADDITIVE);

        DrawModel(m_model.GetModel(), position, m_model.GetScale(), Fade(Color{60, 170, 255, 255}, alpha));

        EndBlendMode();
    }
}
