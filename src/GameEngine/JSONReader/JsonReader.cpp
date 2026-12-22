//
// Created by roksa on 2026-12-22.
//

#include "JsonReader.h"

#include <iostream>

#include "raylib.h"

namespace GameEngine::SpacePirate {
   std::optional<nlohmann::json> ParseJsonString(const std::string_view content) {
      try {
         return nlohmann::json::parse(content);
      } catch (const nlohmann::json::parse_error &e) {
         std::cerr << "Failed to open file: " << e.what() << std::endl;
         return std::nullopt;
      }
   }

   std::optional<nlohmann::json> LoadJsonFile(const char *path) {
      PHYSFS_File *file = PHYSFS_openRead(path);

      if (!file) {
         std::cerr << "Failed to open file: " << path << std::endl;
         TraceLog(LOG_WARNING, "Not found in pak: %s", path);
         return std::nullopt;
      }

      const PHYSFS_sint64 size = PHYSFS_fileLength(file);
      if (size < 0) {
         PHYSFS_close(file);
         return std::nullopt;
      }

      std::string content(static_cast<size_t>(size), '\0');
      const PHYSFS_sint64 read = PHYSFS_readBytes(file, content.data(), size);
      PHYSFS_close(file);

      return (read != size) ? std::nullopt : ParseJsonString(content);
   }
}
