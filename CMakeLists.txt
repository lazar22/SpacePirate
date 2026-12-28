cmake_minimum_required(VERSION 3.21)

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

add_executable(SpacePirate ${SPACEPIRATE_SOURCES})

target_include_directories(SpacePirate PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(SpacePirate PRIVATE
        raylib
        nlohmann_json::nlohmann_json
        $<IF:$<TARGET_EXISTS:PhysFS::PhysFS>,PhysFS::PhysFS,PhysFS::PhysFS-static>
)

if (WIN32)
    target_link_libraries(SpacePirate PRIVATE winmm gdi32 opengl32)

    add_custom_command(TARGET SpacePirate POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:SpacePirate>
            "$<TARGET_FILE_DIR:SpacePirate>"
            COMMAND_EXPAND_LISTS
            COMMENT "Copying runtime DLLs to output directory"
    )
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