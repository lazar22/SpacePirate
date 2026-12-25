//
// Created by roksa on 2026-12-25.
//

#include "ModelLoader.h"
#include <iostream>

#include "raymath.h"

namespace GameEngine::SpacePirate {
    void ModelLoader::Load3DModel(const std::string &modelPath, const float modelSize) {
        if (hasModel) {
            Unload3DModel();
        }

        if (!modelPath.empty()) {
            m_model = LoadModel(modelPath.c_str());
            hasModel = (m_model.meshCount > 0);
        }

        if (!hasModel) {
            std::cerr << "Failed to load model from: " << modelPath << std::endl;
            Mesh fallbackMesh = GenMeshSphere(1.0f, 16, 16);
            m_model = LoadModelFromMesh(fallbackMesh);
            hasModel = true;
        }

        const BoundingBox box = GetModelBoundingBox(m_model);
        const Vector3 size = Vector3Subtract(box.max, box.min);
        const float largest = std::max({size.x, size.y, size.z});
        m_modelSize = modelSize;
        m_modelScale = largest > 0.0f ? modelSize / largest : 1.0f;
    }

    void ModelLoader::Unload3DModel() {
        UnloadModel(m_model);
        m_model = {};
        hasModel = false;
    }
}
