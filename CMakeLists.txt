
cmake_minimum_required(VERSION 3.25)

project(scales_Experiment LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# SDL2 finden
find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)

# Alle Quelldateien des Spiels sammeln
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# main.cpp aus der Spiellogik entfernen
list(FILTER GAME_SOURCES EXCLUDE REGEX "/main\\.cpp$")

# Spiellogik als Bibliothek bereitstellen
add_library(game_core STATIC
    ${GAME_SOURCES}
)

target_include_directories(game_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(game_core PUBLIC
    PkgConfig::SDL2
    PkgConfig::SDL2_TTF
)

# Normales Spielprogramm
add_executable(scales_Experiment
    src/main.cpp
)

target_link_libraries(scales_Experiment PRIVATE
    game_core
)

# Tests
include(CTest)

if(BUILD_TESTING)

    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )
    FetchContent_MakeAvailable(googletest)
    file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp"
    )

    add_executable(GameTests
        ${TEST_SOURCES}
    )

    target_link_libraries(GameTests PRIVATE
        game_core
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(GameTests)
    get_target_property(
    GTEST_INCLUDES
    GTest::gtest
    INTERFACE_INCLUDE_DIRECTORIES
)

message(STATUS "GoogleTest includes: ${GTEST_INCLUDES}")
endif()
