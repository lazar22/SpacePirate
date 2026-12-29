#include <iostream>
#include "raylib.h"
#include "raymath.h"

#include <Game/Player/PlayerController.h>

#include <GameEngine/JSONReader/JsonReader.h>
#include <GameEngine/KeyBindings.h>
#include <GameEngine/engine.h>

#include "GameEngine/Preferences.h"

int main(int argc, char **argv) {
    const auto prefs = GameEngine::SpacePirate::Preferences::LoadOrCreate();
    GameEngine::SpacePirate::Engine spacePirateEngine(prefs, "Space Pirate");

    if (!spacePirateEngine.loadAssets(argv)) {
        std::cerr << "Failed to load assets" << std::endl;
        return 1;
    }

    spacePirateEngine.Run();

    return 0;
}
