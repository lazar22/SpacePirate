//
// Created by roksa on 2026-12-31.
//

#include "SaveSystem.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <random>
#include <string>

#include "monocypher.h"
#include "raylib.h"

namespace fs = std::filesystem;

namespace GameEngine::SpacePirate::SaveSystem {
    namespace {
        // File layout: magic+version (5) | nonce (24) | mac (16) | encrypted JSON
        constexpr std::array<uint8_t, 5> HEADER = {'S', 'P', 'S', 'V', 1};
        constexpr size_t NONCE_SIZE = 24;
        constexpr size_t MAC_SIZE = 16;
        constexpr size_t PREFIX_SIZE = HEADER.size() + NONCE_SIZE + MAC_SIZE;

        // Change these to your own random bytes BEFORE releasing. Changing them later breaks old saves.
        constexpr uint8_t KEY[32] = {
            0x4b, 0x91, 0x2e, 0xd7, 0x08, 0xac, 0x63, 0xf5, 0x1a, 0xbe, 0x70, 0x39, 0xc4, 0x52, 0x8d, 0xe6,
            0x27, 0x9f, 0x04, 0xb8, 0x6a, 0xd1, 0x3c, 0x85, 0xfa, 0x10, 0x57, 0xcb, 0x72, 0xae, 0x49, 0x0d
        };

        fs::path SaveDir() {
            return fs::path(GetApplicationDirectory()) / "saves";
        }

        // "Save_07.sav" -> 7, anything else -> 0
        int IndexOf(const fs::path &path) {
            const std::string name = path.filename().string();
            int index = 0;
            char tail = 0;
            if (path.extension() != ".sav") return 0;
            if (std::sscanf(name.c_str(), "Save_%d.sa%c", &index, &tail) != 2) return 0;
            return index;
        }
    }

    std::vector<fs::path> ListSaves() {
        std::vector<std::pair<fs::file_time_type, fs::path> > found;
        std::error_code ec;

        for (fs::directory_iterator it(SaveDir(), ec), end; !ec && it != end; it.increment(ec)) {
            if (IndexOf(it->path()) <= 0) continue;
            std::error_code timeError;
            const auto time = fs::last_write_time(it->path(), timeError);
            if (!timeError) found.emplace_back(time, it->path());
        }

        std::sort(found.begin(), found.end(), [](const auto &a, const auto &b) { return a.first > b.first; });

        std::vector<fs::path> paths;
        for (auto &entry: found) paths.push_back(std::move(entry.second));
        return paths;
    }

    bool Write(const fs::path &path, const nlohmann::json &data) {
        const std::string plain = data.dump();
        std::vector<uint8_t> bytes(PREFIX_SIZE + plain.size());
        std::copy(HEADER.begin(), HEADER.end(), bytes.begin());

        uint8_t *nonce = bytes.data() + HEADER.size();
        uint8_t *mac = nonce + NONCE_SIZE;
        uint8_t *cipher = mac + MAC_SIZE;

        std::random_device random; // new nonce on every write
        for (size_t i = 0; i < NONCE_SIZE; ++i) nonce[i] = static_cast<uint8_t>(random());

        crypto_aead_lock(cipher, mac, KEY, nonce, HEADER.data(), HEADER.size(),
                         reinterpret_cast<const uint8_t *>(plain.data()), plain.size());

        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);

        // Write to a temp file first, so a crash can't destroy the old save
        fs::path temp = path;
        temp += ".tmp";
        {
            std::ofstream file(temp, std::ios::binary | std::ios::trunc);
            file.write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
            file.close();
            if (!file) {
                std::cerr << "Failed to write save: " << temp << std::endl;
                return false;
            }
        }

        fs::rename(temp, path, ec);
        if (ec) {
            std::cerr << "Failed to replace save: " << ec.message() << std::endl;
            return false;
        }
        return true;
    }

    std::optional<nlohmann::json> Read(const fs::path &path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) return std::nullopt;

        const std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
        if (bytes.size() < PREFIX_SIZE || !std::equal(HEADER.begin(), HEADER.end(), bytes.begin())) {
            return std::nullopt;
        }

        const uint8_t *nonce = bytes.data() + HEADER.size();
        const uint8_t *mac = nonce + NONCE_SIZE;
        const uint8_t *cipher = mac + MAC_SIZE;

        std::string plain(bytes.size() - PREFIX_SIZE, '\0');
        if (crypto_aead_unlock(reinterpret_cast<uint8_t *>(plain.data()), mac, KEY, nonce,
                               HEADER.data(), HEADER.size(), cipher, plain.size()) != 0) {
            std::cerr << "Save is damaged or was edited: " << path << std::endl;
            return std::nullopt;
        }

        auto data = nlohmann::json::parse(plain, nullptr, false);
        if (!data.is_object()) return std::nullopt;
        return data;
    }

    std::optional<Slot> CreateNew(const nlohmann::json &data) {
        int highest = 0;
        for (const auto &path: ListSaves()) highest = std::max(highest, IndexOf(path));

        char name[32];
        std::snprintf(name, sizeof(name), "Save_%02d.sav", highest + 1);

        const fs::path path = SaveDir() / name;
        if (!Write(path, data)) return std::nullopt;
        return Slot{path, data};
    }

    std::optional<Slot> LoadLatest() {
        for (const auto &path: ListSaves()) {
            if (auto data = Read(path)) return Slot{path, std::move(*data)};
        }
        return std::nullopt;
    }
}
