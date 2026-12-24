//
// Created by roksa on 2026-12-25.
//

#include "WorldManager.h"
#include "raymath.h"

namespace GameEngine::SpacePirate {
    void WorldManager::DrawVisible(const Camera3D &cam) {
        const Vector3 camForward = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
        const Vector3 queryCenter = Vector3Add(cam.position, Vector3Scale(camForward, m_forwardBais));
        const ChunkCoord centerChunk = WorldToChunk(queryCenter, m_chunkSize);

        for (int dx = -m_viewRadius; dx <= m_viewRadius; dx++) {
            for (int dz = -m_viewRadius; dz <= m_viewRadius; dz++) {
                for (int dy = -m_viewRadius; dy <= m_viewRadius; dy++) {
                    const ChunkCoord coord{centerChunk.x + dx, centerChunk.y + dy, centerChunk.z + dz};
                    auto it = m_chunks.find(coord);
                    if (it == m_chunks.end()) {
                        continue;
                    }

                    const Chunk &chunk = it->second;
                    for (const WorldEntity &entity: chunk.entities) {
                        Vector3 toObj = Vector3Subtract(entity.position, cam.position);
                        float distSq = Vector3LengthSqr(toObj);
                        if (distSq > 0.0001f) {
                            float forwardDot = Vector3DotProduct(Vector3Normalize(toObj), camForward);
                            if (forwardDot < -0.2f && distSq > entity.radius * entity.radius) {
                                continue;
                            }
                        }

                        Model &model = m_modelCache[entity.modelId];

                        const Matrix rotX = MatrixRotateX(entity.rotation.x);
                        const Matrix rotY = MatrixRotateY(entity.rotation.y);
                        const Matrix rotZ = MatrixRotateZ(entity.rotation.z);
                        model.transform = MatrixMultiply(rotZ, MatrixMultiply(rotX, rotY));

                        DrawModel(model, entity.position, entity.scale, WHITE);
                    }
                }
            }
        }
    }
}
