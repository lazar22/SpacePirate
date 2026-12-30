#include <iostream>
#include "raylib.h"
#include "raymath.h"

#include <Game/Player/PlayerController.h>

#include <GameEngine/JSONReader/JsonReader.h>
#include <GameEngine/KeyBindings.h>
#include <GameEngine/engine.h>

#include "GameEngine/Preferences.h"

int main(int argc, char **argv) {
    std::set_terminate([]() {
        std::cerr << "TERMINATE called\n";
        std::abort();
    });

    try {
        const auto prefs = GameEngine::SpacePirate::Preferences::LoadOrCreate();
        GameEngine::SpacePirate::Engine spacePirateEngine(prefs, "Space Pirate");

        if (!spacePirateEngine.loadAssets(argv)) return 1;

        TraceLog(LOG_INFO, "MAIN: calling Run");
        spacePirateEngine.Run();
    } catch (const std::exception &e) {
        std::cerr << "CRASH: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
