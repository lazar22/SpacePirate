//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_PLAYERCONTROLLER_H
#define SPACEPIRATE_PLAYERCONTROLLER_H

#include "MovementController/MovementController.h"

namespace Game::SpacePirate {
    class PlayerController {
    public:
        PlayerController(Vector3 startPos, GameEngine::SpacePirate::KeyBindings keyBindings);

        void Update(float deltaTime);

        void Draw(void) const;

        [[nodiscard]] Camera3D GetCamera(void) const { return m_playerCam; }

    private:
        Vector3 m_camOffset = {10.0f, 10.0f, 10.0f};
        Vector3 m_currentPos;
        Camera3D m_playerCam;

        Mesh m_playerMesh;
        Model m_playerModel;

        MovementController *m_movementController{nullptr};

        static constexpr float m_speed{5.0f};
        static constexpr float m_acceleration{20.0f};
        static constexpr float m_drag{2.5f};

        float m_FOV{60.0f};
    };
}

#endif //SPACEPIRATE_PLAYERCONTROLLER_H
