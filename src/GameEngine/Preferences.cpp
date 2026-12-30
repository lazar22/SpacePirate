//
// Created by roksa on 2026-12-30.
//

#include "Preferences.h"

#include <fstream>
#include <iostream>
#include <string>
#include <nlohmann/json.hpp>
#include "raylib.h"

namespace GameEngine::SpacePirate::Preferences {
    static std::string FilePath(void) {
        return std::string(GetApplicationDirectory()) + "preferences.json";
    }

    template<typename T>
    static void ReadKey(const nlohmann::json &j, const char *name, T &key) {
        key = static_cast<T>(j.value(name, static_cast<int>(key)));
    }

    bool Save(const Data &data) {
        nlohmann::json j = {
            {"width", data.windowWidth},
            {"height", data.windowHeight},
            {"fps", data.windowFPSLock},
            {"fullscreen", data.fullscreen},
            {"vsync", data.vsync},
            {"msaa", data.msaa},
            {"volume", data.volume},
        };

        for (const auto &[name, member]: KEY_TABLE) {
            j["keys"][name] = data.keyBindings.*member;
        }


        std::ofstream file(FilePath());
        file << j.dump(4);
        return file.good();
    }

    Data LoadOrCreate(void) {
        Data data;
        std::ifstream file(FilePath());

        if (!file) {
            Save(data);
            return data;
        }

        try {
            const auto j = nlohmann::json::parse(file);
            data.windowWidth = j.value("width", data.windowWidth);
            data.windowHeight = j.value("height", data.windowHeight);
            data.windowFPSLock = j.value("fps", data.windowFPSLock);
            data.fullscreen = j.value("fullscreen", data.fullscreen);
            data.vsync = j.value("vsync", data.vsync);
            data.msaa = j.value("msaa", data.msaa);
            data.volume = j.value("volume", data.volume);

            const auto keys = j.value("keys", nlohmann::json::object());
            for (const auto &[name, member]: KEY_TABLE) {
                data.keyBindings.*member = keys.value(name, data.keyBindings.*member);
            }
        } catch (const nlohmann::json::exception &e) {
            std::cerr << "Bad preferences.json: " << e.what() << std::endl;
            return Data{};
        };

        return data;
    }
}
