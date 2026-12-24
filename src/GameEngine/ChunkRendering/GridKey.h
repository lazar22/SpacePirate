//
// Created by roksa on 2026-12-25.
//

#ifndef SPACEPIRATE_GRIDKEY_H
#define SPACEPIRATE_GRIDKEY_H
#include <cmath>
#include <cstddef>
#include <vector>

#include "raylib.h"

namespace GameEngine::SpacePirate {
    struct WorldEntity {
        uint32_t id;
        uint32_t modelId;
        Vector3 position;
        Vector3 rotation;
        float scale = 1.0f;
        float radius = 1.0f;
    };

    struct ChunkCoord {
        int x{0};
        int y{0};
        int z{0};

        bool operator==(const ChunkCoord &other) const {
            return x == other.x && y == other.y && z == other.z;
        }
    };

    struct ChunkHash {
        std::size_t operator()(const ChunkCoord &coord) const {
            return (static_cast<size_t>(coord.x) * 73856093) ^
                   (static_cast<size_t>(coord.y) * 19349663) ^
                   (static_cast<size_t>(coord.z) * 83492791);
        }
    };

    inline ChunkCoord WorldToChunk(const Vector3 pos, const float chunkSize) {
        return {
            static_cast<int>(std::floor(pos.x / chunkSize)),
            static_cast<int>(std::floor(pos.y / chunkSize)),
            static_cast<int>(std::floor(pos.z / chunkSize))
        };
    }

    struct Chunk {
        std::vector<WorldEntity> entities;
    };
}

#endif //SPACEPIRATE_GRIDKEY_H
