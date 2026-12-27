//
// Created by roksa on 2026-12-25.
//

#ifndef SPACEPIRATE_MODELLOADER_H
#define SPACEPIRATE_MODELLOADER_H
#include <string>

#include "raylib.h"

namespace GameEngine::SpacePirate {
    class ModelLoader {
    public:
        ModelLoader() = default;

        ModelLoader(const ModelLoader &) = delete;

        ModelLoader &operator=(const ModelLoader &) = delete;

    public:
        ~ModelLoader() { Unload3DModel(); };

        void Load3DModel(const std::string &modelPath, float modelSize);

        void Unload3DModel(void);

        Model GetModel(void) const { return m_model; };

        void SetTransform(const Matrix &transform) { m_model.transform = transform; }

        [[nodiscard]] bool IsLoaded() const { return hasModel; }

        [[nodiscard]] float GetScale() const { return m_modelScale; }

        void SetShader(const Shader &shader) const {
            for (int i = 0; i < m_model.materialCount; i++) m_model.materials[i].shader = shader;
        }

    private:
        Model m_model{};

        float m_modelScale{0};
        float m_modelSize{0};

        bool hasModel{false};
    };
}

#endif //SPACEPIRATE_MODELLOADER_H
