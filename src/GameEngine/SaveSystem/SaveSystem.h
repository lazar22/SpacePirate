//
// Created by roksa on 2026-12-31.
//

#ifndef SPACEPIRATE_SAVESYSTEM_H
#define SPACEPIRATE_SAVESYSTEM_H

#include <filesystem>
#include <optional>
#include <vector>
#include <nlohmann/json.hpp>

namespace GameEngine::SpacePirate::SaveSystem {
    struct Slot {
        std::filesystem::path path;
        nlohmann::json data;
    };

    std::vector<std::filesystem::path> ListSaves(void);

    std::optional<Slot> CreateNew(const nlohmann::json &data);

    bool Write(const std::filesystem::path &path, const nlohmann::json &data);

    std::optional<nlohmann::json> Read(const std::filesystem::path &path);

    std::optional<Slot> LoadLatest(void);
}

#endif //SPACEPIRATE_SAVESYSTEM_H
