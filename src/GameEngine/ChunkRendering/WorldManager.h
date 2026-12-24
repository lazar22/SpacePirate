//
// Created by roksa on 2026-12-25.
//

#ifndef SPACEPIRATE_WORLDMANAGER_H
#define SPACEPIRATE_WORLDMANAGER_H
#include <cstdint>
#include <unordered_map>

#include "GridKey.h"
#include "raylib.h"

namespace GameEngine::SpacePirate {
    class WorldManager {
    public:
        void DrawVisible(const Camera3D &cam);

    private:
        const float m_chunkSize{500.0f};
        const int m_viewRadius{2};
        const float m_forwardBais{350.0f};

        std::unordered_map<ChunkCoord, Chunk, ChunkHash> m_chunks;
        std::vector<Model> m_modelCache;
    };
}

#endif //SPACEPIRATE_WORLDMANAGER_H
