cmake_minimum_required(VERSION 3.16)
project(LuaRPG VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LUA REQUIRED IMPORTED_TARGET lua5.4)
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(LuaRPG
    src/main.cpp
    src/game/Game.cpp
    src/game/Player.cpp
    src/game/Enemy.cpp
    src/combat/CombatSystem.cpp
    src/ui/GameUI.cpp
    src/graphics/BattleScene.cpp
    src/extensions/LuaEngine.cpp
    src/extensions/EnemyManager.cpp
)

target_include_directories(LuaRPG PRIVATE src)
target_link_libraries(LuaRPG PRIVATE
    PkgConfig::LUA
    sfml-graphics
    sfml-window
    sfml-system
)

target_compile_options(LuaRPG PRIVATE
    -Wall -Wextra -Wpedantic
)

target_compile_definitions(LuaRPG PRIVATE
    LUA_RPG_EXTENSIONS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/extensions"
    LUA_RPG_FONT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/DejaVuSans.ttf"
    LUA_RPG_RESOURCES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources"
)
