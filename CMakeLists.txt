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

add_executable(SpacePirate ${SPACEPIRATE_SOURCES}
        src/Game/Menus/MainMenu/mainmenu.cpp
        src/Game/Menus/MainMenu/mainmenu.h
        src/Game/Menus/MenuInterface.h
        src/GameEngine/GUI/Components/Button/Button.cpp
        src/GameEngine/GUI/Components/Button/Button.h
        src/GameEngine/GUI/Components/components.h
        src/GameEngine/GUI/Components/Slider/Slider.cpp
        src/GameEngine/GUI/Components/Slider/Slider.h
        src/GameEngine/GUI/Theme/Theme.cpp
        src/GameEngine/GUI/Theme/Theme.h
        src/GameEngine/Preferences.cpp
        src/GameEngine/Preferences.h)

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

if (WIN32)
    find_program(MAKENSIS_EXECUTABLE NAMES makensis
            PATHS
            "C:/Program Files (x86)/NSIS"
            "C:/Program Files/NSIS"
    )
    set(NSI_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/installer/SpacePirateInstaller.nsi")

    if (MAKENSIS_EXECUTABLE AND EXISTS "${NSI_SCRIPT}")
        set(INSTALLER_DEPS SpacePirate)
        if (TARGET PackAssets)
            list(APPEND INSTALLER_DEPS PackAssets)
        endif ()

        add_custom_target(PackageInstaller
                COMMAND "${MAKENSIS_EXECUTABLE}"
                "-DBUILD_DIR=$<TARGET_FILE_DIR:SpacePirate>"
                "-DOUTFILE=${CMAKE_BINARY_DIR}/SpacePirateSetup.exe"
                "${NSI_SCRIPT}"
                WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
                DEPENDS ${INSTALLER_DEPS}
                COMMENT "Building SpacePirateSetup.exe with NSIS"
                VERBATIM
        )
        message(STATUS "NSIS found: ${MAKENSIS_EXECUTABLE} (PackageInstaller target enabled)")
    else ()
        if (NOT MAKENSIS_EXECUTABLE)
            message(WARNING "makensis not found; PackageInstaller target was not created.")
        endif ()
        if (NOT EXISTS "${NSI_SCRIPT}")
            message(WARNING "NSIS script missing at ${NSI_SCRIPT}; PackageInstaller target was not created.")
        endif ()
    endif ()
endif ()