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
        const nlohmann::json j = {
            {"width", data.windowWidth},
            {"height", data.windowHeight},
            {"fps", data.windowFPSLock},
            {"fullscreen", data.fullscreen},
            {"vsync", data.vsync},
            {"msaa", data.msaa},
            {"volume", data.volume},
            {
                "keys",
                {"forward", static_cast<int>(data.keyBindings.forwardKey)},
                {"backwords", static_cast<int>(data.keyBindings.backwardKey)},
                {"left", static_cast<int>(data.keyBindings.leftKey)},
                {"right", static_cast<int>(data.keyBindings.rightKey)},
                //{"interact", static_cast<int>(data.keyBindings.interactKey)} // Mouse key
            }
        };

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
            ReadKey(keys, "forward", data.keyBindings.forwardKey);
            ReadKey(keys, "backwords", data.keyBindings.backwardKey);
            ReadKey(keys, "left", data.keyBindings.leftKey);
            ReadKey(keys, "right", data.keyBindings.rightKey);
            ReadKey(keys, "boost", data.keyBindings.boostKey);
            ReadKey(keys, "toggleMouse", data.keyBindings.mouseLockKey);
            // ReadKey(keys, "interact", data.keyBindings.interactKey);
        } catch (const nlohmann::json::exception &e) {
            std::cerr << "Bad preferences.json: " << e.what() << std::endl;
            return Data{};
        };

        return data;
    }
}
