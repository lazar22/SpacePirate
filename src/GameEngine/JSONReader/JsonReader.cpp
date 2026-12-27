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

   unsigned char *LoadFromDisk(const char *path, int *size) {
      *size = 0;
      if (path[0] == '.' && path[1] == '/') path += 2;

      PHYSFS_File *file = PHYSFS_openRead(path);
      TraceLog(LOG_INFO, "PAK: %s -> %s", path, file ? "found" : "NOT FOUND");
      if (!file) return nullptr;

      const PHYSFS_sint64 len = PHYSFS_fileLength(file);
      unsigned char *data = nullptr;
      if (len > 0) data = static_cast<unsigned char *>(MemAlloc(static_cast<unsigned int>(len)));
      if (data && PHYSFS_readBytes(file, data, len) == len) {
         *size = static_cast<int>(len);
      } else {
         MemFree(data);
         data = nullptr;
      }
      PHYSFS_close(file);
      return data;
   }

   char *LoadTextFromDisk(const char *path) {
      PHYSFS_File *file = PHYSFS_openRead(path);
      if (!file) return nullptr;

      const PHYSFS_sint64 len = PHYSFS_fileLength(file);
      char *text = len >= 0 ? static_cast<char *>(MemAlloc(static_cast<unsigned int>(len + 1))) : nullptr;
      if (text && PHYSFS_readBytes(file, text, len) == len) {
         text[len] = '\0';
      } else {
         MemFree(text);
         text = nullptr;
      }
      PHYSFS_close(file);
      return text;
   }
}
