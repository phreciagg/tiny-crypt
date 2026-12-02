# --- MAIN --- #

cmake_minimum_required(VERSION 3.25)

project(tiny-crypt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(tiny-crypt main.cpp)

include(FetchContent)

target_link_libraries(
    tiny-crypt 
    PRIVATE SFML::Graphics nlohmann_json::nlohmann_json
)

# --- SFML --- #

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
)

FetchContent_MakeAvailable(SFML)

# --- json reader ---

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)

FetchContent_MakeAvailable(json)

# --- main game ---

configure_file(
    "../assets/ui/main-menu.png"
    "assets/ui/main-menu.png"
    COPYONLY
)

configure_file(
    "../assets/ui/pause-menu.png"
    "assets/ui/pause-menu.png"
    COPYONLY
)

configure_file(
    "../assets/ui/settings-menu.png"
    "assets/ui/settings-menu.png"
    COPYONLY
)

configure_file(
    "../assets/ui/LilitaOne-Regular.ttf"
    "assets/ui/LilitaOne-Regular.ttf"
    COPYONLY
)

foreach(room IN ITEMS start combat boss)
    configure_file("../rooms/${room}.json" "rooms/${room}.json" COPYONLY)
endforeach()

configure_file(
    "../assets/ui/rooms/room-normal.png"
    "assets/ui/rooms/room-normal.png"
    COPYONLY
)

configure_file(
    "../assets/ui/doors/door-normal-right-open.png"
    "assets/ui/doors/door-normal-right-open.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/player.png"
    "assets/ui/sprites/player.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/tear.png"
    "assets/ui/sprites/tear.png"
    COPYONLY
)

configure_file(
    "../assets/ui/menu-background.png"
    "assets/ui/menu-background.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/enemy-1-fly.png"
    "assets/ui/sprites/enemy-1-fly.png"
    COPYONLY
)

configure_file(
    "../assets/ui/game-over.png"
    "assets/ui/game-over.png"
    COPYONLY
)

configure_file(
    "../assets/ui/doors/door-normal-right-closed.png"
    "assets/ui/doors/door-normal-right-closed.png"
    COPYONLY
)

configure_file(
    "../assets/ui/doors/door-normal-left-open.png"
    "assets/ui/doors/door-normal-left-open.png"
    COPYONLY
)

configure_file(
    "../assets/ui/doors/door-normal-left-closed.png"
    "assets/ui/doors/door-normal-left-closed.png"
    COPYONLY
)

configure_file(
    "../assets/ui/rooms/room-boss.png"
    "assets/ui/rooms/room-boss.png"
    COPYONLY
)

configure_file(
    "../assets/ui/doors/door-boss-top-open.png"
    "assets/ui/doors/door-boss-top-open.png"
    COPYONLY
)

configure_file(
    "../assets/ui/doors/door-boss-top-closed.png"
    "assets/ui/doors/door-boss-top-closed.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/boss.png"
    "assets/ui/sprites/boss.png"
    COPYONLY
)

configure_file(
    "../assets/ui/victory.png"
    "assets/ui/victory.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/enemy-boss-tear.png"
    "assets/ui/sprites/enemy-boss-tear.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/enemy-2.png"
    "assets/ui/sprites/enemy-2.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/enemy-3.png"
    "assets/ui/sprites/enemy-3.png"
    COPYONLY
)
