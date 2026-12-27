//
// Created by roksa on 2026-12-22.
//

#ifndef SPACEPIRATE_JSONREADER_H
#define SPACEPIRATE_JSONREADER_H

#include <nlohmann/json.hpp>
#include <optional>
#include <string_view>
#include <physfs.h>

namespace GameEngine::SpacePirate {
    std::optional<nlohmann::json> ParseJsonString(std::string_view content);

    std::optional<nlohmann::json> LoadJsonFile(const char *path);

    unsigned char *LoadFromDisk(const char *path, int *size);

    char *LoadTextFromDisk(const char *path);
}

#endif //SPACEPIRATE_JSONREADER_H
