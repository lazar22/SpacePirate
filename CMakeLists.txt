cmake_minimum_required(VERSION 3.20)

project(
        SpacePirate
        LANGUAGES CXX
        DESCRIPTION "Game where you play as a space pirate"
        VERSION 0.0.0
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RAYLIB_SRC_DIR "C:/raylib/raylib" CACHE PATH "Path to raylib source folder")

file(GLOB_RECURSE SPACEPIRATE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
add_subdirectory("${RAYLIB_SRC_DIR}" "${CMAKE_BINARY_DIR}/raylib-build")

find_package(nlohmann_json CONFIG REQUIRED)
find_package(PhysFS CONFIG REQUIRED)

target_compile_definitions(raylib PRIVATE SUPPORT_FILEFORMAT_JPG=1)

add_executable(SpacePirate ${SPACEPIRATE_SOURCES}
        src/GameEngine/engine.h
        src/GameEngine/engine.cpp
        src/Game/Player/CameraController/CameraController.cpp
        src/Game/Player/CameraController/CameraController.h
        src/GameEngine/ChunkRendering/GridKey.h
        src/GameEngine/ChunkRendering/WorldManager.cpp
        src/GameEngine/ChunkRendering/WorldManager.h
        src/GameEngine/ModelLoader/ModelLoader.cpp
        src/GameEngine/ModelLoader/ModelLoader.h
        src/Game/Planets/CelestialBody/CelestialBodyManager.cpp
        src/Game/Planets/CelestialBody/CelestialBodyManager.h
        src/Game/Planets/SolarSystem/SolarSystemManager.cpp
        src/Game/Planets/SolarSystem/SolarSystemManager.h)

target_include_directories(SpacePirate PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(SpacePirate PRIVATE
        raylib
        nlohmann_json::nlohmann_json
        $<IF:$<TARGET_EXISTS:PhysFS::PhysFS>,PhysFS::PhysFS,PhysFS::PhysFS-static>   # new
)

if (WIN32)
    target_link_libraries(SpacePirate PRIVATE winmm gdi32 opengl32)
endif ()

if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
endif ()

set(ASSETS_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets")
set(ASSETS_PAK_OUT "$<TARGET_FILE_DIR:SpacePirate>/assets.pak")

if (EXISTS "${ASSETS_SRC_DIR}")
    file(GLOB_RECURSE SPACEPIRATE_ASSETS CONFIGURE_DEPENDS
            "${ASSETS_SRC_DIR}/*"
    )

    add_custom_target(PackAssets
            COMMAND ${CMAKE_COMMAND} -E remove -f "${ASSETS_PAK_OUT}"
            COMMAND ${CMAKE_COMMAND} -E tar "cf" "${ASSETS_PAK_OUT}" --format=zip -- .
            WORKING_DIRECTORY "${ASSETS_SRC_DIR}"
            COMMENT "Packing assets into assets.pak"
            VERBATIM
    )

    add_dependencies(SpacePirate PackAssets)
endif ()