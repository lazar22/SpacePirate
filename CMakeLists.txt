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
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
add_subdirectory("${RAYLIB_SRC_DIR}" "${CMAKE_BINARY_DIR}/raylib-build")

add_executable(SpacePirate ${SPACEPIRATE_SOURCES})

target_include_directories(SpacePirate PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(SpacePirate PRIVATE raylib)

if(WIN32)
    target_link_libraries(SpacePirate PRIVATE winmm gdi32 opengl32)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
endif()