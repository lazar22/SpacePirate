#ifndef SPACEPIRATE_SLINGSHOTCONTROLLER_H
#define SPACEPIRATE_SLINGSHOTCONTROLLER_H

#include <vector>

#include "raylib.h"
#include "Game/Planets/SolarSystem/SolarSystemManager.h"

namespace Game::SpacePirate {
    class SlingshotController {
    public:
        SlingshotController(void) = default;

    public:
        struct Assist {
            bool active{false};
            Vector3 direction{}; // where the ship should fly
            Vector3 onPath{}; // closest point of the line (world space)
            float maxTurn{0.0f}; // radians per second
            float pullRate{0.0f};
        };

        Assist GetAssist(Vector3 shipPos, Vector3 shipDir, float speed);

        // Call when the player is steering: the assist lets go, then eases back in.
        void NotifySteering(void) { m_manualTimer = 1.0f; }

        void Update(float deltaTime, Vector3 shipPos, Vector3 shipDir, float baseSpeed,
                    const SolarSystemManager &solar);

        void DrawGuide(float thickness) const;

        void Cancel(void) { m_boost = 0.0f; }

        void SetArmed(bool armed);

        bool IsArmed(void) const { return m_armed; }

        void SetTier(int tier);

        int GetTier(void) const { return m_tier; }

        float GetBoost(void) const { return m_boost; }

        float GetCharge(void) const;

    private:
        void plan(Vector3 rel, Vector3 shipDir, float bodyRadius);

        float distanceToPath(Vector3 rel) const;

        void release(float baseSpeed);

        void resetRide(void);

    private:
        CelestialBodyManager *m_body{nullptr};
        std::vector<Vector3> m_path;

        Vector3 m_prevRel{};
        Vector3 m_motion{}; // how the ship moved last frame, relative to the planet
        Vector3 m_sweep{};

        int m_tier{0};

        float m_error{0.0f};
        float m_errorSum{0.0f};
        float m_angleSum{0.0f};
        float m_boost{0.0f};

        bool m_armed{false};
        bool m_hasPrev{false};

        size_t m_progress{0}; // segment of the line the ship is on

        CelestialBodyManager *m_rolledBody{nullptr}; // body the tier 2 mistake belongs to
        Vector3 m_planDir{}; // ship direction when the line was planned
        float m_manualTimer{0.0f};
    };
}

#endif //SPACEPIRATE_SLINGSHOTCONTROLLER_H
